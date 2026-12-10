#ifndef BWAMAP_H
#define BWAMAP_H

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class BwaMap
{
public:
    using Value = std::pair<std::string, std::string>;

    struct Work
    {
        std::uint64_t comparisons = 0;
        std::uint64_t records = 0;
    };

private:
    struct Record
    {
        Value pair;
        bool deleted = false;
    };

    using Records = std::vector<Record>;

    struct Segment
    {
        Records white;
        Records black;
        size_t deleted = 0;
    };

    struct Position
    {
        size_t level;
        size_t index;

        bool operator==(const Position &other) const
        {
            return level == other.level && index == other.index;
        }
    };

    static constexpr size_t levelCount = std::numeric_limits<size_t>::digits;
    std::array<Segment, levelCount> segments;
    size_t levels = 0;
    size_t length = 0;
    bool measureWork;
    mutable Work work;

    const Record &at(Position position) const
    {
        return segments[position.level].white[position.index];
    }

    int compare(const std::string &left, const std::string &right) const
    {
        if (measureWork)
            ++work.comparisons;
        return left.compare(right);
    }

    Position locate(const std::string &key) const
    {
        for (size_t level = levels; level > 0; --level)
        {
            const auto &white = segments[level - 1].white;
            auto it = std::lower_bound(white.begin(), white.end(), key,
                [this](const Record &record, const std::string &key)
                {
                    return compare(record.pair.first, key) < 0;
                });
            // При равных ключах живая запись всегда стоит первой.
            if (it != white.end() && !it->deleted && compare(it->pair.first, key) == 0)
                return {level - 1, static_cast<size_t>(it - white.begin())};
        }
        return {levelCount, 0};
    }

    void merge(Records &left, Records &right, Records &result)
    {
        if (measureWork)
            work.records += left.size() + right.size();
        std::merge(std::make_move_iterator(left.begin()), std::make_move_iterator(left.end()),
            std::make_move_iterator(right.begin()), std::make_move_iterator(right.end()),
            std::back_inserter(result), [this](const Record &a, const Record &b)
            {
                const int order = compare(a.pair.first, b.pair.first);
                return order < 0 || (order == 0 && !a.deleted && b.deleted);
            });
        left.clear();
        right.clear();
    }

public:
    explicit BwaMap(bool measureWork = false) : measureWork(measureWork)
    {
    }

    BwaMap(const BwaMap &) = default;

    BwaMap &operator=(const BwaMap &other)
    {
        if (this != &other)
        {
            BwaMap copy(other);
            segments.swap(copy.segments);
            levels = copy.levels;
            length = copy.length;
            measureWork = copy.measureWork;
            work = copy.work;
        }
        return *this;
    }

    // Успешная вставка и удаление инвалидируют указатели и итераторы.
    bool insert(std::string key, std::string value)
    {
        if (locate(key).level != levelCount)
            return false;

        size_t target = 0;
        while (target < levelCount && !segments[target].white.empty())
            ++target;
        if (target == levelCount)
            throw std::length_error("BwaMap: too many records");

        // Выделяем память до того, как начнем перемещать записи.
        for (size_t level = 0; level <= target; ++level)
            segments[level].black.reserve(size_t{1} << level);

        segments[0].black.push_back({{std::move(key), std::move(value)}, false});
        if (measureWork)
            ++work.records;
        size_t deleted = 0;
        for (size_t level = 0; level < target; ++level)
        {
            auto &segment = segments[level];
            merge(segment.white, segment.black, segments[level + 1].black);
            deleted += segment.deleted;
            segment.deleted = 0;
        }
        auto &segment = segments[target];
        segment.white.swap(segment.black);
        segment.deleted = deleted;
        levels = std::max(levels, target + 1);
        ++length;
        return true;
    }

    const std::string *find(const std::string &key) const
    {
        const auto position = locate(key);
        return position.level == levelCount ? nullptr : &at(position).pair.second;
    }

    bool erase(const std::string &key)
    {
        const auto position = locate(key);
        if (position.level == levelCount)
            return false;

        auto &segment = segments[position.level];
        if (position.level == 0)
            segment.white.clear();
        else if (segment.deleted + 1 == segment.white.size() / 2)
        {
            auto &lower = segments[position.level - 1];
            lower.black.reserve(segment.white.size() / 2);
            if (!lower.white.empty())
                segment.black.reserve(segment.white.size());

            segment.white[position.index].deleted = true;
            if (measureWork)
                work.records += segment.white.size();
            for (auto &record : segment.white)
                if (!record.deleted)
                    lower.black.push_back(std::move(record));
            segment.white.clear();
            segment.deleted = 0;

            if (lower.white.empty())
                lower.white.swap(lower.black);
            else
            {
                merge(lower.white, lower.black, segment.black);
                segment.white.swap(segment.black);
                segment.deleted = lower.deleted;
                lower.deleted = 0;
            }
        }
        else
        {
            segment.white[position.index].deleted = true;
            ++segment.deleted;
        }
        --length;
        while (levels > 0 && segments[levels - 1].white.empty())
            --levels;
        return true;
    }

    size_t size() const { return length; }
    bool empty() const { return length == 0; }
    Work getWork() const { return work; }
    void resetWork() { work = {}; }

    class ConstIterator
    {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = Value;
        using difference_type = std::ptrdiff_t;
        using pointer = const Value *;
        using reference = const Value &;

        ConstIterator() : ConstIterator(nullptr, false)
        {
        }

        reference operator*() const { return owner->at(queue.top()).pair; }
        pointer operator->() const { return &**this; }

        ConstIterator &operator++()
        {
            auto position = queue.top();
            queue.pop();
            ++position.index;
            advance(position);
            return *this;
        }

        ConstIterator operator++(int)
        {
            auto copy = *this;
            ++*this;
            return copy;
        }

        bool operator==(const ConstIterator &other) const
        {
            if (owner != other.owner)
                return false;
            if (queue.empty() || other.queue.empty())
                return queue.empty() && other.queue.empty();
            return queue.top() == other.queue.top();
        }

        bool operator!=(const ConstIterator &other) const { return !(*this == other); }

    private:
        friend class BwaMap;

        struct Compare
        {
            const BwaMap *owner;
            bool operator()(Position a, Position b) const
            {
                return owner->at(a).pair.first > owner->at(b).pair.first;
            }
        };

        const BwaMap *owner;
        std::priority_queue<Position, std::vector<Position>, Compare> queue;

        ConstIterator(const BwaMap *owner, bool begin) : owner(owner), queue(Compare{owner})
        {
            if (begin)
                for (size_t level = 0; level < owner->levels; ++level)
                    advance({level, 0});
        }

        void advance(Position position)
        {
            const auto &white = owner->segments[position.level].white;
            while (position.index < white.size() && white[position.index].deleted)
                ++position.index;
            if (position.index < white.size())
                queue.push(position);
        }
    };

    ConstIterator begin() const { return ConstIterator(this, true); }
    ConstIterator end() const { return ConstIterator(this, false); }
};

#endif

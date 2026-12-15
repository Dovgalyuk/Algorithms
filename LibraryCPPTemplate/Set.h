#ifndef SET_TEMPLATE_H
#define SET_TEMPLATE_H

#include "iterator.h"
#include "vector.h"

template <typename Data>
class Set {
private:
    class Item {
    private:
        Data data{};
        bool deleted = false;

    public:

        Item() = default;

        Item(const Data& data) : data(data) {}

        const Data& getData() const {
            return data;
        }

        void markDeleted() {
            deleted = true;
        }

        bool isDeleted() const {
            return deleted;
        }

        void restore() {
            deleted = false;
        }
    };

    typedef  Vector<Item> Items;

    class Segment {
    private:
        Items items;
        bool active = false;
        size_t deletedCount = 0;

    public:
        
        Segment() = default;

        Segment(const Items& items, bool active) : items(items), active(active), deletedCount(0) {}

        Items& getItems() {
            return items;
        }

        const Items& getItems() const {
            return items;
        }
        
        void setItems(const Items& changeItems) {
            items = changeItems;
        }

        bool isActive() const {
            return active;
        }

        void changeActive() {
            this->active = !active;
        }

        size_t getDeletedCount() const {
            return deletedCount;
        }

        void setDeletedCount(size_t c) {
            deletedCount = c;
        }

        bool remove(size_t index) {
            if (items.get(index).isDeleted()) return false;

            items.get(index).markDeleted();
            deletedCount++;

            return true;
        }

        bool restore(size_t index) {
            if (!items.get(index).isDeleted()) return false;

            items.get(index).restore();
            deletedCount--;

            return true;
        }

    };

    typedef  Vector<Segment> Segments;

    Segments white;
    Segments black;

    size_t count = 0;

    void merge(const Items& first, const Items& second, Items& result) {

        result.resize(first.size() + second.size());

        size_t i = 0, j = 0, k = 0;

        while (i < first.size() && j < second.size()) {
            if (first.get(i).getData() <= second.get(j).getData()) {
                result.set(k, first.get(i));
                i++;
                k++;
            } else {
                result.set(k, second.get(j));
                j++;
                k++;
            }
        }

        while (i < first.size()) {
            result.set(k, first.get(i));
            i++;
            k++;
        }

        while (j < second.size()) {
            result.set(k, second.get(j));
            j++;
            k++;
        }
    }

    int binary_search(const Items& items, const Data& data) {
        int left = 0, right = static_cast<int>(items.size()) - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (items.get(mid).getData() < data) {
                left = mid + 1;
            } else if (items.get(mid).getData() > data) {
                right = mid - 1;
            } else {
                return mid;
            }
        }
        return  -1;
    }

    void compact(const Items& items, Items& result) {
        result.resize(0);

        for (size_t i = 0; i < items.size(); i++) {
            if (items.get(i).isDeleted()) continue;
            result.set(result.size(), items.get(i));
        }
    };

    void demote(size_t index) {
        if (index == 0) {
            white.get(index).changeActive();
            return;
        }

        Items temp;
        compact(white.get(index).getItems(), temp);

        if (!white.get(index - 1).isActive()) {

            white.get(index - 1).setItems(temp);
            white.get(index - 1).setDeletedCount(0);

            white.get(index - 1).changeActive();
            white.get(index).changeActive();
            return;
        }

        merge(temp, white.get(index - 1).getItems(), white.get(index).getItems());

        white.get(index).setDeletedCount(white.get(index - 1).getDeletedCount());
        white.get(index - 1).changeActive();
    }
    
public:

    class SetIterator : public Iterator<Data> {
    private:
        const Segments& items;
        Vector<size_t> indexes;
        size_t count = 0;

    public:
        SetIterator(const Segments& items, size_t c) : items(items), count(c) {
            indexes.resize(items.size());
        }

        bool hasNext() const override {
            return count != 0;
        }

        Data next() override {
            if (!hasNext()) throw std::out_of_range("no next item");

            size_t min = items.size();

            for (size_t i = 0; i < items.size(); i++) {
                if (!items.get(i).isActive()) continue;

                size_t& s = indexes.get(i);

                while (s < items.get(i).getItems().size() && items.get(i).getItems().get(s).isDeleted()) {
                    s++;
                }

                if (s == items.get(i).getItems().size()) continue;

                if (min == items.size()) {
                    min = i;
                    continue;
                }

                if (items.get(i).getItems().get(s).getData() < items.get(min).getItems().get(indexes.get(min)).getData()) min = i;
            }

            if (min == items.size()) throw std::out_of_range("no next item");

            Data el = items.get(min).getItems().get(indexes.get(min)).getData();

            ++indexes.get(min);

            count--;

            return el;
        }
    };

    SetIterator iterator() {
        return SetIterator(white, count);
    }

    bool insert(const Data& data) {
        int temp = 0;

        for (size_t i = 0; i < white.size(); i++) {
            if (!white.get(i).isActive()) continue;

            temp = binary_search(white.get(i).getItems(), data);

            if (temp != -1 && white.get(i).getItems().get(temp).isDeleted()) {
                white.get(i).restore(temp);
                count++;
                return true;
            }
            
            if (temp != -1 && !white.get(i).getItems().get(temp).isDeleted()) return false;
        }

        if (black.size() == 0) black.resize(1);
        
        Item item(data);

        black.get(0).getItems().set(0,item);
        black.get(0).setDeletedCount(0);

        if (!black.get(0).isActive()) black.get(0).changeActive();

        size_t i = 0;

        while (i < white.size() && white.get(i).isActive()) {
            if (black.size() <= i + 1 ) black.resize(i + 2);

            merge(black.get(i).getItems(), white.get(i).getItems(), black.get(i + 1).getItems());

            black.get(i + 1).setDeletedCount(black.get(i).getDeletedCount() + white.get(i).getDeletedCount());

            black.get(i).changeActive();
            white.get(i).changeActive();

            if (!black.get(i + 1).isActive()) black.get(i + 1).changeActive();

            i++;
        }

        if (white.size() <= i) white.resize(i + 1);

        white.get(i) = black.get(i);
        black.get(i).changeActive();

        count++;
        return true;
    }

    bool find(const Data& data) {
        int temp = 0;

        for (size_t i = 0; i < white.size(); i++) {
            if (!white.get(i).isActive()) continue;
            
            temp = binary_search(white.get(i).getItems(), data);

            if (temp != -1 && !white.get(i).getItems().get(temp).isDeleted()) return true;
        }
        return false;
    };

    bool remove(const Data& data) {
        int temp = 0;

        for (size_t i = 0; i < white.size(); i++) {
            if (!white.get(i).isActive()) continue;

            temp = binary_search(white.get(i).getItems(), data);

            if (temp != -1 && !white.get(i).getItems().get(temp).isDeleted()) {
                white.get(i).remove(temp);
                count--;

                if (white.get(i).getDeletedCount() >= (white.get(i).getItems().size() / 2)) demote(i);

                return true;
            }
        }
        return false;
    }

    size_t size() const {
        return count;
    };

    bool empty() const {
        return count == 0;
    };
};


#endif //SET_TEMPLATE_H

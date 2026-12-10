#include "bwamap.h"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
using Reference = std::map<std::string, std::string>;

void check(bool condition, const char *message)
{
    if (!condition)
        throw std::runtime_error(message);
}

std::string makeKey(size_t index)
{
    const auto digits = std::to_string(index);
    return "key_" + std::string(digits.size() < 12 ? 12 - digits.size() : 0, '0') + digits;
}

std::string makeValue(size_t index)
{
    return "value_" + std::to_string(index);
}

std::vector<size_t> shuffledIndices(size_t count, std::uint32_t seed)
{
    std::vector<size_t> indices(count);
    std::iota(indices.begin(), indices.end(), size_t{0});
    std::mt19937 random(seed);
    std::shuffle(indices.begin(), indices.end(), random);
    return indices;
}

void compareContents(const BwaMap &map, const Reference &reference)
{
    check(map.size() == reference.size(), "Неверный размер словаря");
    auto actual = map.begin();
    const auto end = map.end();
    for (const auto &expected : reference)
    {
        check(actual != end && actual->first == expected.first && actual->second == expected.second,
            "Неверная пара при обходе");
        ++actual;
    }
    check(actual == end, "Лишние пары при обходе");
}

void testUnit()
{
    BwaMap map;
    check(map.empty() && map.begin() == map.end(), "Неверное состояние пустого словаря");
    check(map.find("") == nullptr && !map.erase(""), "Пустой словарь содержит ключ");
    check(map.insert("", "") && !map.insert("", "other"), "Ошибка вставки дубликата");
    const auto value = map.find("");
    check(value && value->empty(), "Ошибка чтения пустого значения");
    check(map.erase("") && map.find("") == nullptr, "Ошибка удаления пустого ключа");
    check(map.insert("", "new"), "Ошибка повторной вставки удаленного ключа");

    Reference reference{{"", "new"}};
    for (size_t i = 0; i < 257; ++i)
    {
        const auto key = makeKey(i);
        check(map.insert(key, makeValue(i)), "Не удалось вставить новый ключ");
        reference.emplace(key, makeValue(i));
        compareContents(map, reference);
    }

    std::mt19937 random(17);
    for (size_t i = 0; i < 20000; ++i)
    {
        const auto key = makeKey(random() % 400);
        const auto nextValue = makeValue(i);
        switch (random() % 3)
        {
        case 0:
            check(map.insert(key, nextValue) == reference.emplace(key, nextValue).second,
                "Расхождение при вставке");
            break;
        case 1:
            check(map.erase(key) == (reference.erase(key) != 0), "Расхождение при удалении");
            break;
        case 2:
        {
            const auto actual = map.find(key);
            const auto expected = reference.find(key);
            check(expected == reference.end() ? !actual : actual && *actual == expected->second,
                "Расхождение при поиске");
            break;
        }
        }
        if (i % 31 == 0)
            compareContents(map, reference);
    }
    compareContents(map, reference);
    BwaMap copy(map);
    compareContents(copy, reference);
    copy = map;
    const auto first = copy.begin();
    auto next = first;
    check(next++ == first && next != first, "Ошибка копирования или продвижения итератора");
}

void checkWork(const BwaMap &map, size_t comparisons, size_t records, const char *message)
{
    const auto work = map.getWork();
    std::cout << message << ',' << work.comparisons << ',' << work.records << '\n';
    check(work.comparisons <= comparisons && work.records <= records, message);
}

void testScaling()
{
    std::cout << "phase,comparisons,records\n";
    for (const size_t power : {12, 14, 16, 18})
    {
        const size_t count = (size_t{1} << power) - 1;
        const size_t searchBudget = count * power * (power + 3);
        const size_t moveBudget = count * power * 8;
        const auto indices = shuffledIndices(count, 42);
        BwaMap map(true);
        std::cout << "N=" << count << '\n';

        for (const auto index : indices)
            check(map.insert(makeKey(index), makeValue(index)), "Ошибка нагрузочной вставки");
        checkWork(map, searchBudget, moveBudget, "insert");

        map.resetWork();
        for (const auto index : indices)
            check(map.find(makeKey(index)) != nullptr, "Ключ потерян после вставки");
        checkWork(map, searchBudget, 0, "find_hit");

        map.resetWork();
        for (const auto index : indices)
            check(map.find(makeKey(index + count)) == nullptr, "Ложное совпадение");
        checkWork(map, searchBudget, 0, "find_miss");

        map.resetWork();
        for (const auto index : indices)
        {
            const auto key = makeKey(index);
            check(map.erase(key) && map.insert(key, "updated"), "Ошибка повторной вставки");
        }
        checkWork(map, searchBudget * 2, moveBudget * 2, "erase_then_insert");
        check(map.size() == count, "Изменился размер словаря");

        map.resetWork();
        for (const auto index : indices)
        {
            const auto key = makeKey(index);
            check(map.erase(key) && !map.erase(key), "Ошибка нагрузочного удаления");
        }
        checkWork(map, searchBudget * 2, moveBudget, "erase");
        check(map.empty() && map.begin() == map.end(), "После удаления остались записи");
    }
}

} // namespace

int main(int argc, char *argv[])
{
    try
    {
        if (argc == 1)
            testUnit();
        else if (argc == 2 && std::string(argv[1]) == "--scaling")
            testScaling();
        else
            throw std::runtime_error("TestBwaMapCPPTemplate [--scaling]");
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

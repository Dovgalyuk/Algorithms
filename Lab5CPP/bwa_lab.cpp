#include "bwamap.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <stdexcept>
#include <unordered_map>
#include <vector>

using BwaValue = BwaMap::Value;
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

void generate(const std::string &filename, size_t count, std::uint32_t seed)
{
    std::ofstream output(filename);
    if (!output)
        throw std::runtime_error("Не удалось открыть файл для записи: " + filename);

    for (const auto index : shuffledIndices(count, seed))
        output << makeKey(index) << '\t' << makeValue(index) << '\n';
    output.close();
    if (!output)
        throw std::runtime_error("Ошибка записи: " + filename);
}

template <typename Callback>
size_t readPairs(const std::string &filename, Callback consume)
{
    std::ifstream input(filename);
    if (!input)
        throw std::runtime_error("Не удалось открыть файл: " + filename);

    size_t count = 0;
    std::string line;
    while (std::getline(input, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const auto tab = line.find('\t');
        if (tab == std::string::npos || line.find('\t', tab + 1) != std::string::npos)
            throw std::runtime_error("Неверная строка TSV: " + std::to_string(count + 1));
        consume(BwaValue{line.substr(0, tab), line.substr(tab + 1)});
        ++count;
    }
    if (input.bad() || !input.eof())
        throw std::runtime_error("Ошибка чтения: " + filename);
    return count;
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

void testLarge(const std::string &filename)
{
    const size_t count = 1000000;
    generate(filename, count, 42);
    BwaMap map;
    const auto read = readPairs(filename, [&map](BwaValue pair)
    {
        check(map.insert(std::move(pair.first), std::move(pair.second)), "Дубликат в большом файле");
    });
    check(read == count && map.size() == count, "Неверный размер большого словаря");
    size_t index = 0;
    for (const auto &pair : map)
    {
        check(pair.first == makeKey(index) && pair.second == makeValue(index),
            "Неверная пара при обходе большого словаря");
        ++index;
    }
    check(index == count, "Неверное число пар при обходе");
    for (const auto keyIndex : shuffledIndices(count, 13))
    {
        const auto key = makeKey(keyIndex);
        const auto value = map.find(key);
        check(value && *value == makeValue(keyIndex), "Ошибка поиска в большом словаре");
        check(map.erase(key), "Ошибка удаления из большого словаря");
    }
    check(map.empty() && map.begin() == map.end(), "После удаления остались записи");
}

bool addPair(BwaMap &map, BwaValue pair)
{
    return map.insert(std::move(pair.first), std::move(pair.second));
}

template <typename Map>
bool addPair(Map &map, BwaValue pair)
{
    return map.emplace(std::move(pair.first), std::move(pair.second)).second;
}

template <typename Map>
void benchmark(const char *name, const std::string &filename, const std::vector<BwaValue> &pairs,
    bool includeRead, size_t run, std::ostream &output)
{
    Map map;
    bool unique = true;
    const auto start = std::chrono::steady_clock::now();
    if (includeRead)
        readPairs(filename, [&](BwaValue pair)
        {
            unique &= addPair(map, std::move(pair));
        });
    else
        for (const auto &pair : pairs)
            unique &= addPair(map, pair);
    const auto end = std::chrono::steady_clock::now();
    check(unique && map.size() == pairs.size(), "Не удалось вставить все пары при замере");
    const std::chrono::duration<double, std::milli> elapsed = end - start;
    output << pairs.size() << ',' << name << ',' << (includeRead ? "load" : "insert") << ','
        << run << ',' << elapsed.count() << '\n';
}

void runBenchmarks(const std::string &filename)
{
    std::vector<BwaValue> pairs;
    readPairs(filename, [&pairs](BwaValue pair) { pairs.push_back(std::move(pair)); });
    check(!pairs.empty(), "Файл для замеров пуст");
    for (const bool includeRead : {false, true})
        for (size_t run = 1; run <= 5; ++run)
            for (size_t offset = 0; offset < 3; ++offset)
                switch ((run + offset) % 3)
                {
                case 0:
                    benchmark<BwaMap>("BWA", filename, pairs, includeRead, run, std::cout);
                    break;
                case 1:
                    benchmark<Reference>("std::map", filename, pairs, includeRead, run, std::cout);
                    break;
                case 2:
                    benchmark<std::unordered_map<std::string, std::string>>(
                        "std::unordered_map", filename, pairs, includeRead, run, std::cout);
                    break;
                }
}

unsigned long long parseNumber(const std::string &argument)
{
    check(!argument.empty() && argument.find_first_not_of("0123456789") == std::string::npos,
        "Ожидается целое неотрицательное число");
    return std::stoull(argument);
}

int main(int argc, char *argv[])
{
    try
    {
        const std::string mode = argc > 1 ? argv[1] : "";
        if (mode == "--unit" && argc == 2)
            testUnit();
        else if (mode == "--scaling" && argc == 2)
            testScaling();
        else if (mode == "--large" && argc == 3)
            testLarge(argv[2]);
        else if (mode == "--generate" && (argc == 4 || argc == 5))
        {
            const auto count = parseNumber(argv[3]);
            const auto seed = argc == 5 ? parseNumber(argv[4]) : 42;
            check(count <= std::numeric_limits<size_t>::max(), "Слишком много записей");
            check(seed <= std::numeric_limits<std::uint32_t>::max(), "Слишком большой seed");
            generate(argv[2], static_cast<size_t>(count), static_cast<std::uint32_t>(seed));
        }
        else if (mode == "--benchmark" && argc >= 3)
        {
            std::cout << "count,container,mode,run,milliseconds\n" << std::setprecision(9);
            for (int i = 2; i < argc; ++i)
                runBenchmarks(argv[i]);
        }
        else
        {
            std::cerr << "BwaLab --unit | --scaling | --large FILE\n"
                << "BwaLab --generate FILE N [SEED] | --benchmark FILE [FILE ...]\n";
            return 1;
        }
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

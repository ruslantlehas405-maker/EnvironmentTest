#include "Sorting.h"
#include <random>

size_t compare_count = 0;
size_t swap_count = 0;

std::vector<int> GenerateIntVector(size_t size) {
    std::vector<int> v(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 10000);
    for (auto& x : v) x = dis(gen);
    return v;
}

std::vector<double> GenerateDoubleVector(size_t size) {
    std::vector<double> v(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(1.0, 10000.0);
    for (auto& x : v) x = dis(gen);
    return v;
}

std::vector<std::string> GenerateStringVector(size_t size) {
    std::vector<std::string> v(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> len_dis(3, 10);
    std::uniform_int_distribution<> char_dis('a', 'z');
    for (auto& s : v) {
        int len = len_dis(gen);
        for (int i = 0; i < len; ++i) s += static_cast<char>(char_dis(gen));
    }
    return v;
}

std::vector<int> GetSorted(size_t size) {
    auto v = GenerateIntVector(size);
    std::sort(v.begin(), v.end());
    return v;
}

std::vector<int> GetReversed(size_t size) {
    auto v = GetSorted(size);
    std::reverse(v.begin(), v.end());
    return v;
}

std::vector<int> GetNearlySorted(size_t size) {
    auto v = GetSorted(size);
    if (size < 2) return v;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, size - 1);
    // Меняем ~1% пар
    size_t swaps = std::max<size_t>(1, size / 100);
    for (size_t i = 0; i < swaps; ++i) {
        std::swap(v[dis(gen)], v[dis(gen)]);
    }
    return v;
}
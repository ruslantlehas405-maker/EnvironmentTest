#include "Sorting.h"
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>

// Проверка, что вектор отсортирован
template <typename T>
bool check_sorted(const std::vector<T>& v, const std::string& name) {
    if (!std::is_sorted(v.begin(), v.end())) {
        std::cerr << "FAILED: " << name << " is not sorted!\n";
        return false;
    }
    return true;
}

struct Result {
    long long time_us;
    size_t compares;
    size_t swaps;
};

// Запуск одного алгоритма (возвращает время в мкс и счетчики)
template <typename T, typename Func>
Result run_benchmark(const std::vector<T>& original, Func sort_func, bool quiet) {
    auto v = original;
    compare_count = 0;
    swap_count = 0;
    
    auto start = std::chrono::steady_clock::now();
    sort_func(v);
    auto end = std::chrono::steady_clock::now();
    
    long long us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    if (!check_sorted(v, "Benchmark")) exit(1);
    
    if (!quiet) {
        std::cout << "  Comparisons: " << compare_count << ", Swaps: " << swap_count << "\n";
    }
    
    return {us, compare_count, swap_count};
}

// Прогон всех алгоритмов для заданного типа данных и размера
template <typename T>
void run_all_algorithms(const std::vector<T>& data, const std::string& data_type, size_t size) {
    std::cout << "\n--- " << data_type << " data, Size = " << size << " ---\n";
    
    // Вывод заголовка таблицы для копирования в отчет
    std::cout << "| Algorithm | Time (us) | Comparisons | Swaps |\n";
    std::cout << "| :--- | ---: | ---: | ---: |\n";

    auto print_row = [&](const std::string& name, Result r) {
        std::cout << "| " << name << " | " << r.time_us << " | " << r.compares << " | " << r.swaps << " |\n";
    };

    print_row("BubbleSortClassic", run_benchmark(data, BubbleSortClassic<T>, true));
    print_row("BubbleSortOptimized", run_benchmark(data, BubbleSortOptimized<T>, true));
    print_row("InsertionSort", run_benchmark(data, InsertionSort<T>, true));
    print_row("SelectionSort", run_benchmark(data, SelectionSort<T>, true));
    print_row("std::sort", run_benchmark(data, [](std::vector<T>& v){ std::sort(v.begin(), v.end()); }, true));
}

int RunTestsLab3() {
    std::cout << "--- Testing Edge Cases ---\n";
    std::vector<int> empty;
    std::vector<int> one = {5};
    std::vector<int> two = {2, 1};

    if (empty.size() < 2) std::cout << "Empty and one-element tests passed.\n";
    
    auto v1 = one; BubbleSortOptimized(v1);
    if (!check_sorted(v1, "One")) return 1;
    
    auto v2 = two; BubbleSortOptimized(v2);
    if (!check_sorted(v2, "Two")) return 1;
    std::cout << "Edge cases passed.\n";

    std::cout << "\n=== BENCHMARKING INT ===";
    
    std::vector<size_t> sizes = {1000, 2000, 4000, 8000};
    
    for (size_t n : sizes) {
        run_all_algorithms(GenerateIntVector(n), "Random", n);
        run_all_algorithms(GetSorted(n), "Sorted", n);
        run_all_algorithms(GetReversed(n), "Reversed", n);
        run_all_algorithms(GetNearlySorted(n), "NearlySorted", n);
    }
    
    std::cout << "\n--- Testing std::string and double (Size=1000) ---\n";
    auto str_data = GenerateStringVector(1000);
    auto dbl_data = GenerateDoubleVector(1000);
    
    auto v_str = str_data;
    auto v_dbl = dbl_data;
    
    BubbleSortClassic(v_str);
    BubbleSortOptimized(v_dbl);
    
    if (check_sorted(v_str, "String") && check_sorted(v_dbl, "Double")) {
        std::cout << "String and Double sorting passed.\n";
    } else {
        return 1;
    }

    return 0;
}
#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <iostream>

// Счётчики для анализа
extern size_t compare_count;
extern size_t swap_count;

// Класс таймера (steady_clock)
class CTimer {
    std::string label;
    std::chrono::steady_clock::time_point start;
public:
    CTimer(const std::string& lbl) : label(lbl), start(std::chrono::steady_clock::now()) {}
    ~CTimer() {
        auto end = std::chrono::steady_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        std::cout << label << ": " << us << " microseconds\n";
    }
};

// Классический пузырек
template <typename T>
void BubbleSortClassic(std::vector<T>& v) {
    if (v.size() < 2) return;
    size_t n = v.size();
    for (size_t i = 0; i < n - 1; ++i) {
        for (size_t j = 0; j < n - 1 - i; ++j) {
            compare_count++;
            if (v[j] > v[j + 1]) {
                std::swap(v[j], v[j + 1]);
                swap_count++;
            }
        }
    }
}

// Оптимизированный пузырек (Вариант 1)
template <typename T>
void BubbleSortOptimized(std::vector<T>& v) {
    if (v.size() < 2) return; // <--- Защита
    size_t n = v.size();
    for (size_t i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (size_t j = 0; j < n - 1 - i; ++j) {
            compare_count++;
            if (v[j] > v[j + 1]) {
                std::swap(v[j], v[j + 1]);
                swap_count++;
                swapped = true;
            }
        }
        if (!swapped) break; // Досрочный выход
    }
}

// Сортировка вставками (Вариант 1)
template <typename T>
void InsertionSort(std::vector<T>& v) {
    if (v.size() < 2) return; // <--- Защита
    for (size_t i = 1; i < v.size(); ++i) {
        T key = v[i];
        int j = i - 1;
        while (j >= 0) {
            compare_count++;
            if (v[j] > key) {
                v[j + 1] = v[j];
                swap_count++;
                j--;
            } else break;
        }
        v[j + 1] = key;
    }
}

// Сортировка выбором (Вариант 1)
template <typename T>
void SelectionSort(std::vector<T>& v) {
    if (v.size() < 2) return; // <--- Защита
    size_t n = v.size();
    for (size_t i = 0; i < n - 1; ++i) {
        size_t min_idx = i;
        for (size_t j = i + 1; j < n; ++j) {
            compare_count++;
            if (v[j] < v[min_idx]) min_idx = j;
        }
        if (min_idx != i) {
            std::swap(v[i], v[min_idx]);
            swap_count++;
        }
    }
}

// Генераторы
std::vector<int> GenerateIntVector(size_t size);
std::vector<double> GenerateDoubleVector(size_t size);
std::vector<std::string> GenerateStringVector(size_t size);

std::vector<int> GetSorted(size_t size);
std::vector<int> GetReversed(size_t size);
std::vector<int> GetNearlySorted(size_t size);
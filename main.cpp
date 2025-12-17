#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include "shell_sort.h"
#include "quick_sort.h"

template<typename T>
void printArray(const std::string& name, const std::vector<T>& arr, int limit = 20) {
    std::cout << name << " [" << arr.size() << " elements]: ";
    if (arr.size() <= limit) {
        for (const auto& elem : arr) {
            std::cout << elem << " ";
        }
    }
    else {
        for (int i = 0; i < 5; i++) std::cout << arr[i] << " ";
        std::cout << "... ";
        for (int i = arr.size() - 5; i < arr.size(); i++) std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}

template<typename T>
bool isSorted(const std::vector<T>& arr) {
    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

void generateRandomArray(std::vector<int>& arr, int size) {
    arr.resize(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(1, 10000);

    for (int i = 0; i < size; i++) {
        arr[i] = distrib(gen);
    }
}

int main() {
    std::cout << "=== ADVANCED SORTING ALGORITHMS (SEMINAR 3) ===\n\n";

   
    std::cout << "Test 1: Small array\n";
    std::vector<int> arr1 = { 64, 34, 25, 12, 22, 11, 90, 5, 8, 3, 1, 7, 9, 2 };
    std::vector<int> arr2 = arr1;
    std::vector<int> arr3 = arr1; 

    printArray("Original array", arr1);

   
    auto start = std::chrono::high_resolution_clock::now();
    shellSort(arr1);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration1 = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

   
    start = std::chrono::high_resolution_clock::now();
    quickSort(arr2);
    end = std::chrono::high_resolution_clock::now();
    auto duration2 = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

   
    start = std::chrono::high_resolution_clock::now();
    std::sort(arr3.begin(), arr3.end());
    end = std::chrono::high_resolution_clock::now();
    auto duration3 = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    std::cout << "Shell Sort: " << (isSorted(arr1) ? "OK" : "FAILED") << "\n";
    std::cout << "Quick Sort: " << (isSorted(arr2) ? "OK" : "FAILED") << "\n";
    std::cout << "std::sort: " << (isSorted(arr3) ? "OK" : "FAILED") << "\n";

    std::cout << "Execution time:\n";
    std::cout << "  Shell Sort: " << duration1.count() << " ?s\n";
    std::cout << "  Quick Sort: " << duration2.count() << " ?s\n";
    std::cout << "  std::sort: " << duration3.count() << " ?s\n\n";

    
    std::cout << "Test 2: Already sorted array\n";
    std::vector<int> sorted_arr(1000);
    for (int i = 0; i < 1000; i++) sorted_arr[i] = i;
    std::vector<int> sorted_copy1 = sorted_arr;
    std::vector<int> sorted_copy2 = sorted_arr;

    shellSort(sorted_copy1);
    quickSort(sorted_copy2);

    std::cout << "Shell Sort on sorted array: " << (isSorted(sorted_copy1) ? "OK" : "FAILED") << "\n";
    std::cout << "Quick Sort on sorted array: " << (isSorted(sorted_copy2) ? "OK" : "FAILED") << "\n\n";

    
    std::cout << "Test 3: Reverse order array\n";
    std::vector<int> reversed(1000);
    for (int i = 0; i < 1000; i++) reversed[i] = 999 - i;
    std::vector<int> reversed_copy1 = reversed;
    std::vector<int> reversed_copy2 = reversed;

    shellSort(reversed_copy1);
    quickSort(reversed_copy2);

    std::cout << "Shell Sort on reversed array: " << (isSorted(reversed_copy1) ? "OK" : "FAILED") << "\n";
    std::cout << "Quick Sort on reversed array: " << (isSorted(reversed_copy2) ? "OK" : "FAILED") << "\n\n";

    
    std::cout << "Test 4: Large random array (10,000 elements)\n";
    std::vector<int> large1, large2;
    generateRandomArray(large1, 10000);
    large2 = large1;

    start = std::chrono::high_resolution_clock::now();
    shellSort(large1);
    end = std::chrono::high_resolution_clock::now();
    duration1 = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    start = std::chrono::high_resolution_clock::now();
    quickSort(large2);
    end = std::chrono::high_resolution_clock::now();
    duration2 = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Shell Sort: " << duration1.count() << " ms\n";
    std::cout << "Quick Sort: " << duration2.count() << " ms\n";
    std::cout << "Both sorted correctly: " << (isSorted(large1) && isSorted(large2) ? "YES" : "NO") << "\n\n";

    
    std::cout << "Test 5: Array with duplicates\n";
    std::vector<int> duplicates = { 5, 2, 8, 2, 5, 8, 1, 9, 5, 2, 1, 1, 7, 3, 3, 4 };
    std::vector<int> duplicates_copy1 = duplicates;
    std::vector<int> duplicates_copy2 = duplicates;

    printArray("Original", duplicates);
    shellSort(duplicates_copy1);
    quickSort(duplicates_copy2);
    printArray("Shell Sort", duplicates_copy1);
    printArray("Quick Sort", duplicates_copy2);

    
    std::cout << "\nTest 6: Double type array\n";
    std::vector<double> darr = { 5.5, 2.2, 8.8, 1.1, 9.9, 3.3, 7.7, 4.4, 6.6 };
    std::vector<double> darr_copy = darr;

    printArray("Original double", darr);
    shellSort(darr);
    quickSort(darr_copy);
    printArray("Shell Sort", darr);
    printArray("Quick Sort", darr_copy);

    return 0;
}
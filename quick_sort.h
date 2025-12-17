#ifndef QUICK_SORT_H
#define QUICK_SORT_H

#include <vector>
#include <algorithm>

template<typename T>
int partition(std::vector<T>& arr, int low, int high) {
    
    T pivot = arr[low + (high - low) / 2];

    int i = low - 1;
    int j = high + 1;

    while (true) {
        
        do {
            i++;
        } while (arr[i] < pivot);

       
        do {
            j--;
        } while (arr[j] > pivot);

        
        if (i >= j) {
            return j;
        }

       
        std::swap(arr[i], arr[j]);
    }
}

template<typename T>
void quickSort(std::vector<T>& arr, int low, int high) {
    if (low < high) {
       
        int pi = partition(arr, low, high);

        
        quickSort(arr, low, pi);
        quickSort(arr, pi + 1, high);
    }
}

template<typename T>
void quickSort(std::vector<T>& arr) {
    if (arr.empty()) return;
    quickSort(arr, 0, static_cast<int>(arr.size()) - 1);
}

#endif
#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <cstddef>
#include <span>

namespace analysis {

    template <typename T, size_t N>
    void QuickSort(std::span<T,N> arr, int start, int stop);

    template <typename T, size_t N>
    int partition(std::span<T,N> arr, int leftend, int rightend);

    template <typename T, size_t N>
    void MergeSort(std::span<T,N> arr, int left, int right, std::span<T,N> temp);

    template <typename T, size_t N>
    void merge(std::span<T,N> arr, int left, int leftend, int right, int rightend, 
        std::span<T,N> temp);

    // template <typename T, size_t N>
    // double HeapSort(std::span<T, N>& arr);

    // template <typename T, size_t N>
    // void Average(std::span<T,N> data);

    // void Median();
    // void Mode();
    // void Reverse();

    // void Sum();
    // void Min();
    // void Max();

    // void convolve();
    // void correlate();
    // void fft();
    // void ifft();
    // void dft();
    // void idft();

    // void Print();
} // namespace

#endif
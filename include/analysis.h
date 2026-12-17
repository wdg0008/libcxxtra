#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <cstddef>
#include <span>
#include <stdexcept>

namespace analysis {

    using std::span;
    using std::dynamic_extent;

    template <typename T, size_t N>
    void QuickSort(span<T,N> vals, int start, int stop) { // the wrapper function for quicksort
        if (start < stop) { // the call is valid because there are elements to sort
            int partitionIndex = partition(vals, start, stop); // find the partition
            QuickSort(vals, start, partitionIndex - 1);
            QuickSort(vals, partitionIndex + 1, stop);
        }
        return; // skips to here on a bad call, arrives here on a good one
    }

    template <typename T, size_t N>
    int partition(span<T,N> vals, int lend, int rend) { // the partitioning does ALL the work
        T pivot = vals[(lend+rend)/2]; // the pivot point to start the chaos
        // the pivot is selected at the middle in case it is already sorted
        int i = lend - 1; // left-hand iteraror variable
        int j = rend + 1; // right-hand iterator variable
        while (true) { // looks weird, but lets the return be more elegant
            do { // do-whiles ensure that variables are always valid indices
                i++; // moves i from Left to Right (LTR)
            } while (vals[i] < pivot);
            do {
                j--; // moves j from RIght to Left (RTL)
            } while (vals[j] > pivot);
            if (i >= j) // we got to the middle
                return j; // all done here
            std::swap(vals[i], vals[j]); // swaps like the book, but doesn't have to undo
        }
    }

    template <typename T, size_t N, size_t Nt>
        requires (N == dynamic_extent || Nt == dynamic_extent || Nt >= N)
    void MergeSort(span<T,N> vals, int left, int right, span<T,Nt> temp)
    {
        // if bounds are not known at compile time, check them
        if constexpr (N == dynamic_extent || Nt == dynamic_extent) {
            if (temp.size() < vals.size())
                throw std::invalid_argument("Temporary span is too small");
        }

        if (left < right) { // this means there is data to sort (left < right)
            int mid = (left + right) / 2; // C++ always does the floor of int div
            MergeSort(vals, left, mid, temp);
            MergeSort(vals, mid + 1, right, temp);
            merge(vals, left, mid, mid + 1, right, temp);
        }
        return; // explicit calls to return make me happier (not much, but it helps)
    }

    template <typename T, size_t N, size_t Nt>
    void merge(span<T,N> vals, int left, int lend, int right, int rend, span<T,Nt> temp)
    {        
        // go from 0 to n/2 and (n/2)+1 to n-1
        // each half is already sorted, we are now combining them
        int SaveStart = left;
        int index = left;
        while (left <= lend && right <= rend) { // is this correct? Might should be >= lend
            // all comparisons are based on lowercase version of ASCII strings
            // the LowerString.compare part kind of hurt to write, but the lecture helped a lot.
            if (vals[left] < vals[right]) { // left value goes first
                temp[index++] = vals[left++]; // copy the value to temp
            }
            else if (vals[left] > vals[right]) { // right value goes first
                temp[index++] = vals[right++]; // copy value to temp
            }
            else { // they are equal
                temp[index++] = vals[left++]; // choose the left half arbitrarily
            }
        } // we have reached the end of either the left or right half
        while (left <= lend) { // copy remaining left half data
            temp[index++] = vals[left++]; // copy to each index and then increment
        }
        while (right <= rend) { // copy remaining right half data
            temp[index++] = vals[right++];
        } // everything is now in temp and in the correct position
        for (int i = SaveStart; i <= rend; i++) {
            vals[i] = temp[i]; // copies everything in temp back to A
        }
    }

    // template <typename T, size_t N>
    // double HeapSort(span<T, N>& vals);

    // template <typename T, size_t N>
    // void Average(span<T,N> data);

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
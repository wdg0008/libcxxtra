#include "analysis.h"
#include <algorithm> // for std::swap
#include <cstddef>

namespace analysis {

    template <typename T, size_t N>
    void QuickSort(std::span<T,N> arr, int start, int stop) { // the wrapper function for quicksort
        if (start < stop) { // the call is valid because there are elements to sort
            int partitionIndex = partition(arr, start, stop); // find the partition
            QuickSort(arr, start, partitionIndex - 1);
            QuickSort(arr, partitionIndex + 1, stop);
            // TestDump(data, stop - start, 5); // TODO: REMOVE BEFORE FLIGHT!!!!!
        }
        return; // skips to here on a bad call, arrives here on a good one
    }

    template <typename T, size_t N>
    int partition(std::span<T,N> arr, int leftend, int rightend) { // the partitioning does ALL the work
        T pivot = arr[(leftend+rightend)/2]; // the pivot point to start the chaos
        // the pivot is selected at the middle in case it is already sorted
        int i = leftend - 1; // left-hand iteraror variable
        int j = rightend + 1; // right-hand iterator variable
        while (true) { // looks weird, but lets the return be more elegant
            do { // do-whiles ensure that variables are always valid indices
                i++; // moves i from Left to Right (LTR)
            } while (arr[i] < pivot);
            do {
                j--; // moves j from RIght to Left (RTL)
            } while (arr[j] > pivot);
            if (i >= j) // we got to the middle
                return j; // all done here
            std::swap(arr[i], arr[j]); // swaps like the book, but doesn't have to undo
        }
    }

    template <typename T, size_t N>
    void MergeSort(std::span<T,N> arr, int left, int right, std::span<T,N> temp) {
        if (left < right) { // this means there is data to sort (left < right)
            int mid = (left + right) / 2; // C++ always does the floor of int div
            MergeSort(arr, left, mid, temp);
            MergeSort(arr, mid + 1, right, temp);
            merge(arr, left, mid, mid + 1, right, temp);
        }
        return; // explicit calls to return make me happier (not much, but it helps)
    }

    template <typename T, size_t N>
    void merge(std::span<T,N> arr, int left, int leftend, int right, int rightend, 
        std::span<T,N> temp) {
        // go from 0 to n/2 and (n/2)+1 to n-1
        // each half is already sorted, we are now combining them
        int SaveStart = left;
        int index = left;
        while (left <= leftend && right <= rightend) { // is this correct? Might should be >= leftend
            // all comparisons are based on lowercase version of ASCII strings
            // the LowerString.compare part kind of hurt to write, but the lecture helped a lot.
            if (arr[left] < arr[right]) { // left value goes first
                temp[index++] = arr[left++]; // copy the value to temp
            }
            else if (arr[left] > arr[right]) { // right value goes first
                temp[index++] = arr[right++]; // copy value to temp
            }
            else { // they are equal
                temp[index++] = arr[left++]; // choose the left half arbitrarily
            }
        } // we have reached the end of either the left or right half
        while (left <= leftend) { // copy remaining left half data
            temp[index++] = arr[left++]; // copy to each index and then increment
        }
        while (right <= rightend) { // copy remaining right half data
            temp[index++] = arr[right++];
        } // everything is now in temp and in the correct position
        for (int i = SaveStart; i <= rightend; i++) {
            arr[i] = temp[i]; // copies everything in temp back to A
        }
    }
} // namespace
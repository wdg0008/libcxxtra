#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <cstddef>
#include <cstdlib>
#include <limits>
#include <span>
#include <type_traits>
#include "compat.h"

namespace analysis {

    using std::span;
    using std::dynamic_extent;

    namespace detail {
        template<size_t Nx, size_t Nh, size_t Ny>
        consteval bool validConvExtents()
        {
            if constexpr ((Nx != dynamic_extent && Nx == 0) ||
                (Nh != dynamic_extent && Nh == 0))
            {
                return false;
            }
            else
            {
                constexpr size_t min_x = (Nx == dynamic_extent) ? 1 : Nx;
                constexpr size_t min_h = (Nh == dynamic_extent) ? 1 : Nh;

                if constexpr (min_x > std::numeric_limits<size_t>::max() - (min_h - 1))
                {
                    return false;
                }
                else
                {
                    constexpr size_t min_y = min_x + min_h - 1;
                    return Ny == dynamic_extent || Ny >= min_y;
                }
            }
        }
    }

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
    int MergeSort(span<T,N> vals, int left, int right, span<T,Nt> temp)
    {
        // if bounds are not known at compile time, check them
        if constexpr (N == dynamic_extent || Nt == dynamic_extent) {
            if (temp.size() < vals.size())
                return EXIT_FAILURE;
        }

        if (left < right) { // this means there is data to sort (left < right)
            int mid = (left + right) / 2; // C++ always does the floor of int div
            MergeSort(vals, left, mid, temp);
            MergeSort(vals, mid + 1, right, temp);
            merge(vals, left, mid, mid + 1, right, temp);
        }
        return EXIT_SUCCESS; // explicit calls to return make me happier (not much, but it helps)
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
    // double HeapSort(span<T, N> vals);

    // template <typename T, size_t N>
    // void Average(span<T,N> data);

    // void Median();
    // void Mode();
    // void Reverse();

    // void Sum();
    // void Min();
    // void Max();

    template<typename T, size_t Nx, size_t Nh, size_t Ny>
        requires (std::is_arithmetic_v<T> &&
            detail::validConvExtents<Nx, Nh, Ny>())
    int convolve(
        const std::span<const T, Nx> x,
        const std::span<const T, Nh> h,
        const std::span<T, Ny> y)
    {
        const size_t xlen = x.size();
        const size_t hlen = h.size();
        const size_t ylen = y.size();

        if (xlen == 0 || hlen == 0)
        {
            return EXIT_FAILURE;
        }

        if (xlen > std::numeric_limits<size_t>::max() - (hlen - 1))
            return EXIT_FAILURE;

        const size_t ny = xlen + hlen - 1;
        if (ylen < ny)
            return EXIT_FAILURE;

        const T* RESTRICT xp = x.data();
        const T* RESTRICT hp = h.data();
        T* RESTRICT yp = y.data();

        for (size_t r = 0; r < ny; r++)
        {
            // max(0, r - hlen + 1); // but check to avoid unsigned underflow
            const size_t lo = (r >= hlen) ? r - hlen + 1 : 0;

            // min(xlen-1, r); // but check to avoid unsigned underflow
            const size_t hi = (r < xlen) ? r : (xlen - 1);

            double sum = 0.0;

            for (size_t i = lo; i <= hi; i++) {
                sum += xp[i] * hp[r-i];
            }

            yp[r] = sum;
        }
        return EXIT_SUCCESS;
    }

    // void correlate();
    // void fft();
    // void ifft();
    // void dft();
    // void idft();

    // void Print();
} // namespace

#endif
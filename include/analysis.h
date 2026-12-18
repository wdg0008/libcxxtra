#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <algorithm>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <optional>
#include <span>
#include <type_traits>
#include "compat.h"

namespace analysis {

    using std::span;
    using std::dynamic_extent;
    using std::optional;
    
    template <typename T>
    using rcv = std::remove_cv_t<T>;

    template <typename T>
    concept movable = std::is_move_assignable_v<T> &&
        std::is_move_constructible_v<T>;


    template <size_t N>
    concept nzsize = (N > 0 || N == dynamic_extent); // reject if known empty

    // check the temp array is at least as large as original and nonempty
    template <size_t N, size_t Nt>
    concept minsize = ((Nt >= N) || N == dynamic_extent || Nt == dynamic_extent);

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
        requires nzsize<N>
    void QuickSort(span<T,N> vals, size_t start, size_t stop) { // the wrapper function for quicksort
        if (start < stop) { // the call is valid because there are elements to sort
            size_t partitionIndex = partition(vals, start, stop); // find the partition
            QuickSort(vals, start, partitionIndex - 1);
            QuickSort(vals, partitionIndex + 1, stop);
        }
        return; // skips to here on a bad call, arrives here on a good one
    }

    template <typename T, size_t N>
        requires nzsize<N>
    int partition(span<T,N> vals, size_t lend, size_t rend) { // the partitioning does ALL the work
        T pivot = vals[(lend+rend)/2]; // the pivot point to start the chaos
        // the pivot is selected at the middle in case it is already sorted
        size_t i = lend - 1; // left-hand iteraror variable
        size_t j = rend + 1; // right-hand iterator variable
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
        requires minsize<N, Nt> && nzsize<N> && nzsize<Nt>
    int MergeSort(span<T,N> vals, size_t left, size_t right, span<T,Nt> temp)
    {
        // if bounds are not known at compile time, check them
        if constexpr (N == dynamic_extent || Nt == dynamic_extent) {
            if (temp.size() < vals.size())
                return EXIT_FAILURE;
        }

        if (left < right) { // this means there is data to sort (left < right)
            size_t mid = (left + right) / 2; // C++ always does the floor of int div
            MergeSort(vals, left, mid, temp);
            MergeSort(vals, mid + 1, right, temp);
            merge(vals, left, mid, mid + 1, right, temp);
        }
        return EXIT_SUCCESS; // explicit calls to return make me happier (not much, but it helps)
    }

    template <typename T, size_t N, size_t Nt>
        requires minsize<N, Nt> && nzsize<N> && nzsize<Nt>
    void merge(span<T,N> vals, size_t left, size_t lend, size_t right, size_t rend, span<T,Nt> temp)
    {
        // go from 0 to n/2 and (n/2)+1 to n-1
        // each half is already sorted, we are now combining them
        size_t SaveStart = left;
        size_t index = left;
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
        for (size_t i = SaveStart; i <= rend; i++) {
            vals[i] = temp[i]; // copies everything in temp back to A
        }
    }

    template <typename T, size_t N>
        requires movable<T> && nzsize<N>
    void reverse(const span<T,N> vals) {
        if constexpr (N == dynamic_extent) {
            if (vals.empty()) return;
        }

        for (size_t i = 0; i < vals.size()/2; i++) {
            std::swap(vals[i], vals[vals.size()-1-i]);
        }
    }

    // template <typename T, size_t N>
    // double HeapSort(span<T, N> vals);

    template <typename T, size_t N>
        requires std::is_arithmetic_v<T>
    T sum(const span<const T,N> vals) {
        T sum = 0;
        if (!vals.empty()) { // sum of nothing is zero
            for (T val : vals) {
                sum += val;
            }
        }
        return sum;
    }

    template <typename T, size_t N>
        requires std::is_convertible_v<T, double> && nzsize<N>
    optional<double> mean(const span<const T,N> vals) {
        if constexpr (N == dynamic_extent) {
            if (vals.empty()) return std::nullopt;
        }

        double sum = 0;
        for (T val : vals) {
            sum += val;
        }
        return sum / vals.size();
    }

    template <typename T, size_t N>
        requires std::convertible_to<T, double> && nzsize<N>
    optional<double> geomean(const span<const T, N> vals) {
        if constexpr (N == dynamic_extent) {
            if (vals.empty()) return std::nullopt;
        }
        
        double prod = 1;
        for (T val : vals) {
            prod *= val;
        }
        return pow(prod, 1.0/static_cast<double>(vals.size()));
    }

    template <typename T, size_t N, size_t Nt>
        requires minsize<N, Nt> && nzsize<N> && nzsize<Nt>
    optional<T> median(const span<T,N> vals, const span<T,Nt> temp) {
        // if bounds are not known at compile time, check them
        if constexpr (N == dynamic_extent || Nt == dynamic_extent) {
            if (temp.size() < vals.size() || vals.empty() || temp.empty())
                return std::nullopt;
        }

        MergeSort(vals, 0, vals.size() - 1, temp);
        
        T median = 0;
        median =  vals[vals.size()/2];
        if(!(vals.size() & 1)) { // even size
            median = 0.5 * (median + vals[vals.size()/2 - 1]);
        }
        return median;
    }

    template <typename T, size_t N, size_t Nt>
        requires minsize<N, Nt> && nzsize<N> && nzsize<Nt>
    optional<T> mode(const span<T,N> vals, const span<T,N> temp) {
        // if bounds are not known at compile time, check them
        if constexpr (N == dynamic_extent || Nt == dynamic_extent) {
            if (temp.size() < vals.size() || vals.empty() || temp.empty())
                return std::nullopt;
        }

        // enforce sorting
        MergeSort(vals, 0, vals.size() - 1, temp);

        int counter = 1;
        int maxcount = 1;
        T mode = vals[0];
        for (size_t i = 1; i < vals.size(); i++) {
            if (vals[i] == vals[i-1]) { // match
                counter++;
            } else { // new value
                if (counter > maxcount) {
                    maxcount = counter;
                    mode = vals[i-1];
                }
                counter = 1; // just saw first new element
            }
        }
        if (counter > maxcount) { // did last value change it?
            mode = vals[vals.size()-1];
        }
        return mode;
    }

    template <typename T, size_t N>
        requires std::totally_ordered<T> && nzsize<N>
    optional<T> max(const span<const T, N> vals) {
        if constexpr (N == dynamic_extent) {
            if (vals.empty()) return std::nullopt;
        }

        T currentMax = vals[0];
        for (T val : vals) {
            if (val > currentMax)
                currentMax = val;
        }
        return currentMax;
    }

    template <typename T, size_t N>
        requires std::totally_ordered<T> && nzsize<N>
    optional<T> min(const span<const T, N> vals) {
        if constexpr (N == dynamic_extent) {
            if (vals.empty()) return std::nullopt;
        }

        T currentMin = vals[0];
        for (T val : vals) {
            if (val < currentMin)
                currentMin = val;
        }
        return currentMin;
    }

    template <typename T, size_t N>
        requires std::is_arithmetic_v<T> && nzsize<N>
    optional<T> range(const span<const T, N> vals) {
        if constexpr (N == dynamic_extent) {
            if (vals.empty()) return std::nullopt;
        }
        optional<T> vmax = max(vals);
        optional<T> vmin = min(vals);
        if (vmax && vmin)
            return *vmax - *vmin;
        else
            return std::nullopt;
    }

    template <typename T, size_t N>
        requires std::convertible_to<T, double> && nzsize<N>
    optional<double> variance(const span<const T, N> vals, bool isSamp = 0) {
        optional<double> avg = mean(vals); // checks for 0 length
        if (!avg) {
            return std::nullopt;
        }

        double num = 0;
        for (T val : vals) {
            num += pow(val - *avg, 2);
        }
        double den = vals.size() - (isSamp); // boolean conversion to 1
        return num/den;
    }

    template <typename T, size_t N>
        requires std::convertible_to<T, double> && nzsize<N>
    optional<double> stddev(const span<const T, N> vals, bool isSamp = 0) {
        optional<double> var = variance(vals, isSamp);
        if (var) {
            return std::sqrt(*var);
        } else {
            return std::nullopt;
        }
    }

    template <typename T, size_t N>
        requires std::totally_ordered<T> && nzsize<N>
    optional<size_t> binarySearch(const span<T,N> vals, T value) {
        if constexpr (N == dynamic_extent) {
            if (vals.empty()) return std::nullopt;
        }

        size_t left = 0, right = vals.size();
        while (left < right) {
            size_t mid = left + (right - left) / 2;

            if (vals[mid] == value)
                return mid;
            else if (vals[mid] < value)
                left = mid + 1;
            else
                right = mid;
        }
        return std::nullopt;
    }

    template <typename T, size_t Nx, size_t Nh, size_t Ny>
        requires (std::is_arithmetic_v<T> &&
            detail::validConvExtents<Nx, Nh, Ny>())
    int convolve(const span<const T, Nx> x, const span<const T, Nh> h,
                 const span<T, Ny> y)
    {
        const size_t xlen = x.size();
        const size_t hlen = h.size();
        const size_t ylen = y.size();

        if (xlen == 0 || hlen == 0 ||
            xlen > std::numeric_limits<size_t>::max() - (hlen - 1))
        {
            return EXIT_FAILURE;
        }

        const size_t ycnt = xlen + hlen - 1;
        if (ylen < ycnt)
            return EXIT_FAILURE;

        // promise no aliasing to speed up computation / allow vectorization
        const T* RESTRICT xp = x.data();
        const T* RESTRICT hp = h.data();
        T* RESTRICT yp = y.data();

        for (size_t r = 0; r < ycnt; r++)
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

    // void Print();
} // namespace

#endif
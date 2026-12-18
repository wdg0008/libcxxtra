# libcxxtra

This is my personal utility library of (mostly) portable C++ 20 code.

## Building

This project uses CMake for all of the build configuration. I personally used the [CMake Tools VS Code Extension](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cmake-tools) to make the process a whole lot nicer. This will build both a static and shared[^1] library suitable to your current platform and compiler.

libcxxtra has been compiled successfully with the following toolchains:

- macOS 15 (Intel)
    - Apple Clang 17
- Windows 11 26H2
    - VS 2026 Professional
    - MSYS2 UCRT64 GCC 16
    - Clang 22.1.3
- Ubuntu 26.04
    - GCC 16

## Usage

WIP

## TODO

- Document analysis
- Copy relevant useful code from libcmor (with adaptations)
- Github actions?
- Make some tests

## Roadmap

There are several broad categories of functionality I would like to add in the future. Here's what I've thought of so far.

- [ ] Algorithms
  - [x] QuickSort
  - [x] MergeSort
  - [ ] Timsort
  - [ ] Heapsort
  - [ ] Bucket Sort
  - [ ] Radix Sort
  - [ ] Counting Sort
- [ ] BitConverter
  - [ ] To Type
  - [ ] From type
  - [ ] Reverse Bytes
  - [ ] Join
  - [ ] Split
- [ ] Build Improvements
  - [ ] Update CMakePresets.json to include well-known kits
  - [ ] Specify pedantic warning errors
  - [ ] Enable Link-Time Optimization
  - [ ] Separate library builds
  - [x] Generate both static and dynamic libraries
  - [x] Preserve temporary build artifacts (check macro expansions)
- [ ] Data Structures
  - [ ] Hash Table
  - [ ] Binary Search Tree
  - [ ] B-Tree
  - [ ] Red-Black Tree
  - [ ] AVL tree
  - [ ] Dictionary (Frozen?)
  - [ ] Ring Buffer
  - [ ] Record List
  - [ ] Memory Pool
- [ ] Binary Search
- [ ] Filters
  - [ ] Multiple types:
    - [ ] Butterworth
    - [ ] Chebyshev
    - [ ] Inverse Chebyshev
    - [ ] Elliptic
  - [ ] Order estimation
  - [ ] Normalization
  - [ ] Coefficient calculation
- [ ] Maths
  - [ ] GCD
  - [ ] Euclidean reverse solver
  - [ ] Quadratic solver
  - [x] Quaternions
  - [ ] Statistics
    - [x] Mean (arithmetic)
    - [x] Mean (geometric)
    - [x] Median
    - [x] Mode
    - [x] Range
    - [x] Variance
    - [x] Standard Deviation
  - [ ] Sized division functions
  - [ ] CORDIC
  - [ ] Taylor Series approximations
    - [ ] Exponential and natural log
    - [ ] Trig & Inverse
    - [ ] Hyperbolic Trig & Inverse[^2]
  - [ ] FFT
  - [x] Convolution
- [ ] Radar
  - [ ] Albersheim's equation
  - [ ] Range equation

[^1]: Can be disabled by passing `cmake . -DCXXTRA_BUILD_SHARED=OFF`
[^2]: Not including `acosh` because that one is a royal pain
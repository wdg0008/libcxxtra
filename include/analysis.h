namespace analysis {
    template <typename T>
    void QuickSort(T arr[], int start, int stop);

    template <typename T>
    int partition(T arr[], int leftend, int rightend);

    template <typename T>
    void MergeSort(T arr[], int left, int right, T temp[]);

    template <typename T>
    void merge(T arr[], int left, int leftend, int right, int rightend, T temp[]);

    void HeapSort();

    void Average();
    void Median();
    void Mode();
    void Reverse();

    void Sum();
    void Min();
    void Max();

    void convolve();
    void correlate();
    void fft();
    void ifft();
    void dft();
    void idft();

    void Print();
}

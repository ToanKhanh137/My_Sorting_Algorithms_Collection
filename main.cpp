/*
 * Project: Sorting Algorithms Collection
 * Author: Nguyen Khanh Toan
 * Description: Implementation & Comparison of 6 Standard Sorting Algorithms.
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>   // Đo thời gian
#include <cstdlib>  // Random
#include <ctime>

using namespace std;

// --- 1. BUBBLE SORT O(n^2) ---
void bubbleSort(vector<int> arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
}

// --- 2. SELECTION SORT O(n^2) ---
void selectionSort(vector<int> arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[min_idx])
                min_idx = j;
        swap(arr[min_idx], arr[i]);
    }
}

// --- 3. INSERTION SORT O(n^2) ---
void insertionSort(vector<int> arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// --- 4. MERGE SORT O(n log n) ---
void merge(vector<int>& arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<int>& arr, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(arr, l, m);
    mergeSort(arr, m + 1, r);
    merge(arr, l, m, r);
}

// --- 5. QUICK SORT O(n log n) ---
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return (i + 1);
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// --- 6. HEAP SORT O(n log n) ---
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    if (l < n && arr[l] > arr[largest]) largest = l;
    if (r < n && arr[r] > arr[largest]) largest = r;
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int> arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// --- MAIN FUNCTION ---
int main() {
    srand(time(0));
    int N = 10000; // Số phần tử để test
    vector<int> data(N);
    for(int i=0; i<N; ++i) data[i] = rand() % 10000;

    cout << "=== SORTING ALGORITHMS BENCHMARK (N=" << N << ") ===" << endl;

    // Đo từng thuật toán
    
    auto start = chrono::high_resolution_clock::now();
    bubbleSort(data);
    auto end = chrono::high_resolution_clock::now();
    cout << "1. Bubble Sort:    " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms" << endl;

    start = chrono::high_resolution_clock::now();
    selectionSort(data);
    end = chrono::high_resolution_clock::now();
    cout << "2. Selection Sort: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms" << endl;

    start = chrono::high_resolution_clock::now();
    insertionSort(data);
    end = chrono::high_resolution_clock::now();
    cout << "3. Insertion Sort: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms" << endl;

    vector<int> d_merge = data;
    start = chrono::high_resolution_clock::now();
    mergeSort(d_merge, 0, N - 1);
    end = chrono::high_resolution_clock::now();
    cout << "4. Merge Sort:     " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms" << endl;

    vector<int> d_quick = data;
    start = chrono::high_resolution_clock::now();
    quickSort(d_quick, 0, N - 1);
    end = chrono::high_resolution_clock::now();
    cout << "5. Quick Sort:     " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms" << endl;

    start = chrono::high_resolution_clock::now();
    heapSort(data);
    end = chrono::high_resolution_clock::now();
    cout << "6. Heap Sort:      " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms" << endl;

    return 0;
}

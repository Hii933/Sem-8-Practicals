// sudo apt update
// sudo apt install g++
// g++ --version

#include <iostream>
#include <vector>
#include <omp.h>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

// Sequential Bubble Sort
void bubbleSortSequential(vector<int>& a){
    int n = a.size();
    for(int i = 0; i < n - 1; i++){
        for(int j = 0; j < n - i - 1; j++){
            if(a[j] > a[j+1])
                swap(a[j], a[j+1]);
        }
    }
}

// Parallel Bubble Sort (Odd-Even Transposition Sort)
void bubbleSortParallel(vector<int>& a){
    int n = a.size();

    for(int i = 0; i < n; i++){
        if(i % 2 == 0){
            #pragma omp parallel for
            for(int j = 0; j < n - 1; j += 2){
                if(a[j] > a[j+1])
                    swap(a[j], a[j+1]);
            }
        } else {
            #pragma omp parallel for
            for(int j = 1; j < n - 1; j += 2){
                if(a[j] > a[j+1])
                    swap(a[j], a[j+1]);
            }
        }
    }
}

// Merge function
void merge(vector<int>& a, int l, int m, int r){
    vector<int> temp(r - l + 1);

    int i = l, j = m + 1, k = 0;

    while(i <= m && j <= r){
        if(a[i] <= a[j])
            temp[k++] = a[i++];
        else
            temp[k++] = a[j++];
    }

    while(i <= m) temp[k++] = a[i++];
    while(j <= r) temp[k++] = a[j++];

    for(int i = 0; i < k; i++)
        a[l + i] = temp[i];
}

// Sequential Merge Sort
void mergeSortSequential(vector<int>& a, int l, int r){
    if(l >= r) return;

    int m = (l + r) / 2;

    mergeSortSequential(a, l, m);
    mergeSortSequential(a, m + 1, r);

    merge(a, l, m, r);
}

// Parallel Merge Sort (with cutoff)
void mergeSortParallel(vector<int>& a, int l, int r){
    if(l >= r) return;

    int m = (l + r) / 2;

    if(r - l < 1000){
        mergeSortSequential(a, l, m);
        mergeSortSequential(a, m + 1, r);
    } else {
        #pragma omp task shared(a)
        mergeSortParallel(a, l, m);

        #pragma omp task shared(a)
        mergeSortParallel(a, m + 1, r);

        #pragma omp taskwait
    }

    merge(a, l, m, r);
}

int main(){
    int n = 10000;

    srand(time(0));

    vector<int> data(n);
    for(int i = 0; i < n; i++)
        data[i] = rand() % 10000;

    vector<int> a = data;
    vector<int> b = data;
    vector<int> c = data;
    vector<int> d = data;

    double start, end;

    start = omp_get_wtime();
    bubbleSortSequential(a);
    end = omp_get_wtime();
    cout << "Sequential Bubble Sort Time: " << end - start << " sec\n";

    start = omp_get_wtime();
    bubbleSortParallel(b);
    end = omp_get_wtime();
    cout << "Parallel Bubble Sort Time: " << end - start << " sec\n";

    start = omp_get_wtime();
    mergeSortSequential(c, 0, n - 1);
    end = omp_get_wtime();
    cout << "Sequential Merge Sort Time: " << end - start << " sec\n";

    start = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp single
        mergeSortParallel(d, 0, n - 1);
    }
    end = omp_get_wtime();
    cout << "Parallel Merge Sort Time: " << end - start << " sec\n";

    return 0;
}

// g++ -fopenmp "Pract - 2.cpp" -o sort
// ./sort
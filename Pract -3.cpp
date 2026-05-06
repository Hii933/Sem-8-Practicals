// sudo apt update
// sudo apt install g++
// g++ --version

#include <iostream>
#include <vector>
#include <omp.h>
#include <float.h>
#include <cstdlib>
using namespace std;

int main() {
    int N = 1024;

    vector<float> arr(N);

    // Initialize array with random values
    for(int i = 0; i < N; i++) {
        arr[i] = rand() % 100;
    }

    float sum = 0.0;
    float minVal = FLT_MAX;
    float maxVal = -FLT_MAX;

    // Parallel Reduction using OpenMP
    #pragma omp parallel for reduction(+:sum) reduction(min:minVal) reduction(max:maxVal)
    for(int i = 0; i < N; i++) {
        sum += arr[i];

        if(arr[i] < minVal)
            minVal = arr[i];

        if(arr[i] > maxVal)
            maxVal = arr[i];
    }

    float avg = sum / N;

    // Output results
    cout << "Sum: " << sum << endl;
    cout << "Minimum: " << minVal << endl;
    cout << "Maximum: " << maxVal << endl;
    cout << "Average: " << avg << endl;

    return 0;
}

// g++ -fopenmp "Pract - 3.cpp" -o reduction
// ./reduction
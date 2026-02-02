#include <iostream>
#include <omp.h>
#include <vector>
#include <random>
#include <chrono>



// Function to generate two random integer arrays of given size and range
void generateRandomArrays(std::vector<int>& arr1, std::vector<int>& arr2, int largo, int min, int max) {
    // Connfig the random number generator
    std::random_device rd;  
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distribucion(min, max);

    // Resize the arrays to the specified length
    arr1.resize(largo);
    arr2.resize(largo);

    // Fill the arrays with random integers
    for (int i = 0; i < largo; ++i) {
        arr1[i] = distribucion(gen);
        arr2[i] = distribucion(gen);
    }
}

// Serial integer arrays element-wise sum
std::vector<int> sumArraysSerial(const std::vector<int>& a, const std::vector<int>& b) {
    int n = a.size();
    std::vector<int> result(n);
    for (int i = 0; i < n; ++i) {
        result[i] = a[i] + b[i];
    }
    return result;
}
// Parallel integer arrays element-wise sum using OpenMP
std::vector<int> sumArraysParallel(const std::vector<int>& a, const std::vector<int>& b, int threads) {
    int n = a.size();
    std::vector<int> result(n);

    // Set the number of threads for the next parallel region
    omp_set_num_threads(threads);

    // Parallelize the loop
    #pragma omp parallel for
    for (int i = 0; i < n; ++i) {
        result[i] = a[i] + b[i];
    }

    return  result;
}

// funtion to repeat the sum multiple times and get average time
double averageSumTime(int numIter, const std::vector<int>& a, const std::vector<int>& b, int threads) {
    double totalTime = 0.0;

    // Warm-up:First execution to avoid cold start effects like cache misses
    if (threads > 1) sumArraysParallel(a, b, threads);
    else sumArraysSerial(a, b);

    for (int i = 0; i < numIter; ++i) {
        auto start = std::chrono::high_resolution_clock::now();

        if (threads > 1) {
            auto result = sumArraysParallel(a, b, threads);
            if (result.empty()) return -1; 
        } else {
            auto result = sumArraysSerial(a, b);
            if (result.empty()) return -1;
        }

        auto end = std::chrono::high_resolution_clock::now();
        
        std::chrono::duration<double, std::milli> duracion = end - start;
        totalTime += duracion.count();
    }

    return totalTime / numIter;
}
// Function to print first n elements of an array
void printElements(const std::vector<int>& arr, int n, std::string name = "Array") {
    // User the smaller between n and arr.size()
    int limit = (n > arr.size()) ? arr.size() : n;
    std::cout << "\033[1;32m" << name << " (first " << limit << " elements):\033[0m" << std::endl;
    std::cout << "[ ";
    
    for (int i = 0; i < limit; ++i) {
        std::cout << arr[i];
        
        if (i < limit - 1) {
            std::cout << ", ";
        }
    }
    
    std::cout << " ...]" << std::endl << std::endl;
}

int main() {

    int size;
    int numIterations;
    std::vector<int> arregloA, arregloB;

    // ask user for array size and number of iterations
    std::cout << "\033[1;34mPlease enter the array length: \033[0m";
    std::cin >> size;
    std::cout << "\033[1;34mPlease enter the number of iterations per test: \033[0m";
    std::cin >> numIterations;

    std::cout << "Enter the array length: " << size << "\n";
    std::cout << "Enter the number of iterations per test: " << numIterations << "\n\n";

    // Generate random arrays and print first 10 elements
    generateRandomArrays(arregloA, arregloB, size, 1, 100);
    printElements(arregloA, 10, "Array A");
    printElements(arregloB, 10, "Array B");


    std::cout << "\033[1;33mThreads\t\t" << "Avg Duration (ms)" << "\t" << "Speedup\033[0m\n";

    // Sum the arrays in a serial manner while measuring time
    double duracionSerial = averageSumTime(numIterations, arregloA, arregloB, 1);
    std::cout << "Serial\t\t " << duracionSerial << " ms\n";

    //  Test parallel sum with different number of threads
    int threadsArray[] = {2, 4, 8, 16, 32, 64, 128, 256, 1024, 2048};
    int numThreads = sizeof(threadsArray) / sizeof(threadsArray[0]);

    for (int i = 0; i < numThreads; ++i) {
        if (size >= threadsArray[i]){
            int threads = threadsArray[i];
            double duracionParallel = averageSumTime(numIterations, arregloA, arregloB, threads);   
            std::cout << threads << " \t\t";
            std::cout << duracionParallel << " ms \t\t";
            std::cout << duracionSerial / duracionParallel << "\n";
        }
    }

    return 0;
}

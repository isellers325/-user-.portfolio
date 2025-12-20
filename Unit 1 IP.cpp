#include <iostream>
#include <vector>
#include <chrono>
#include <random>

class RuntimeTracker {
public:
    template <typename Func>
    static long long measure(Func algorithm) {
        auto start = std::chrono::high_resolution_clock::now();
        algorithm();
        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    }
};

// Example algorithm: Bubble Sort
void bubbleSort(std::vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
            }
        }
    }
}

std::vector<int> generateRandomArray(int n) {
    std::vector<int> arr(n);
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(1, 10000);

    for (int i = 0; i < n; i++) {
        arr[i] = dist(rng);
    }
    return arr;
}

int main() {
    std::vector<int> sizes = { 500, 1500, 2500 };

    for (int n : sizes) {
        auto arr = generateRandomArray(n);

        long long runtime = RuntimeTracker::measure([&]() {
            bubbleSort(arr);
            });

        std::cout << "n = " << n
            << " ? runtime = " << runtime
            << " microseconds" << std::endl;
    }

    return 0;
}
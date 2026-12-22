#include <iostream>
#include <ctime>

int binarySearch(int* a, size_t size, int x) {

    if (a == NULL || size == 0) return -1;

    size_t high = size;
    size_t low = 0;
    size_t mid;

    while (high > low) {
        mid = (low + high) / 2;
        if (x == a[mid]) return mid;
        if (x > a[mid]) low = mid + 1;
        else high = mid;
    }

    return -1;
}


int main() {
    size_t size;
    std::cout << "Input size (<=1000): ";
    std::cin >> size;
    if (size > 1000 || size == 0) {
        std::cout << "Err" << std::endl;
        return -1;
    }

    int* arr = new int[size];
    if (arr == NULL) {
        std::cout << "Err" << std::endl;
        return -2;
    }

    for (size_t i = 0; i < size; ++i) std::cin >> arr[i];

    int x;

    std::cout << "Input x: ";
    std::cin >> x;

    time_t start = time(0);
    int index = binarySearch(arr, size, x);
    time_t end = time(0);

    std::cout << "Time required: " << end - start << std::endl;

    if (index == -1) std::cout << "No such element" << std::endl;
    else std::cout << "Index: " << index << std::endl;

    delete[] arr;

    return 0;
}

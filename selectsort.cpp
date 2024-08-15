#include <iostream>

int* selectSort(int* arr, size_t size) {
	if (size <= 0) return NULL;
	if (arr == NULL) return NULL;

	int* sorted = new int[size];
	if (sorted == NULL) return NULL;

	for (size_t j = 0; j < size; j++) {
		size_t smallest = j;
		for (size_t i = 0; i < size; ++i) {
			if (arr[smallest] > arr[i]) {
				smallest = i;
			}
		}

		sorted[j] = arr[smallest];
		arr[smallest] = 2147483647;
	}
	return sorted;
}

int main()
{
	size_t size;
	std::cout << "Size: ";
	std::cin >> size;
	int* arr = new int[size];

	for (size_t i = 0; i < size; ++i) {
		std::cin >> arr[i];
	}

	int* res = selectSort(arr, size);

	for (size_t i = 0; i < size; ++i) {
		std::cout << res[i] << " ";
	}

	std::cout << "\n\n";

	delete[] res;
	delete[] arr;
	return 0;
}
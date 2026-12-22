#include <iostream>
#include <ctime>

size_t* interSearch(int* a, size_t size, int left, int right) {
	if (a == NULL || (size <= 0) || right < left) return NULL;

	bool flag = true;
	size_t mid;
	size_t low = 0, high = size;
	while (low < high) {
		mid = (low + high) / 2;
		if (a[mid] >= left && a[mid] <= right) {
			flag = false;
			break;
		};
		if (a[mid] < left) low = mid + 1;
		else high = mid;
	}

	if (flag) return NULL;

	size_t small = mid, big = mid;

	while (small > 0 && a[small - 1] >= left) small--;
	while (big + 1 < size && a[big + 1] <= right) big++;

	size_t k = big - small + 1;

	size_t* res = new size_t[k + 1];
	if (res == NULL) return NULL;

	res[0] = k;
	for (size_t i = 1; i < k + 1; ++i) res[i] = small + i - 1;
	return res;
}

int main() {
	size_t size;
	std::cout << "Enter size (<=1000): ";
	std::cin >> size;
	if (size > 1000 || size == 0) {
		std::cout << "Err" << std::endl;
		return -1;
	}
	int* arr = new int[size];
	if (arr == NULL) return -2;
	for (size_t i = 0; i < size; ++i) std::cin >> arr[i];

	int left, right;

	std::cout << "Left: ";
	std::cin >> left;
	std::cout << "Right: ";
	std::cin >> right;
	time_t start = time(0);
	size_t* result = interSearch(arr, size, left, right);
	time_t end = time(0);

	if (result == NULL) {
		std::cout << "Err" << std::endl;
		delete[] arr;
		return -3;
	}

	std::cout << "Time required: " << difftime(end, start) << std::endl;

	std::cout << "Indexes:";
	for (size_t i = 1; i < result[0] + 1; ++i) std::cout << " " << result[i];
	std::cout << "\n";

	delete[](arr);
	delete[](result);
	return 0;
}
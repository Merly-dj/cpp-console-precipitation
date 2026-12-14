#include "algorithms.h"
#include <cstring> 
#include <utility> 

using namespace std;

bool checkRain(precipitation* element) {
    return strcmp(element->characteristic, "дождь") == 0;
}

bool checkAmountLessThan1_5(precipitation* element) {
    return element->amount < 1.5;
}

precipitation** filterData(
    precipitation* array[],
    int size,
    bool (*check)(precipitation* element),
    int& result_size
) {
    result_size = 0;
    precipitation** result = new precipitation * [size]; 

    for (int i = 0; i < size; i++) {
        if (check(array[i])) {
            result[result_size] = array[i];
            result_size++;
        }
    }
    return result;
}

int compareByAmount(const precipitation* a, const precipitation* b) {
    if (a->amount < b->amount) return -1;
    if (a->amount > b->amount) return 1;
    return 0;
}

int compareByCharMonthDay(const precipitation* a, const precipitation* b) {
    int cmp = strcmp(a->characteristic, b->characteristic);
    if (cmp != 0) return cmp;

    if (a->month < b->month) return -1;
    if (a->month > b->month) return 1;

    if (a->day < b->day) return -1;
    if (a->day > b->day) return 1;

    return 0;
}

void shakerSort(precipitation* array[], int size, CompareFunc cmp) {
    int left = 0;
    int right = size - 1;
    bool swapped = true;

    while (left < right&& swapped) {
        swapped = false;
        for (int i = left; i < right; i++) {
            if (cmp(array[i], array[i + 1]) > 0) {
                swap(array[i], array[i + 1]);
                swapped = true;
            }
        }
        right--;
        if (!swapped) break;

        swapped = false;
        for (int i = right; i > left; i--) {
            if (cmp(array[i - 1], array[i]) > 0) {
                swap(array[i - 1], array[i]);
                swapped = true;
            }
        }
        left++;
    }
}

void quickSortRec(precipitation* array[], int low, int high, CompareFunc cmp) {
    if (low < high) {
        precipitation* pivot = array[high];
        int i = low - 1;

        for (int j = low; j < high; j++) {
            if (cmp(array[j], pivot) <= 0) {
                i++;
                swap(array[i], array[j]);
            }
        }
        swap(array[i + 1], array[high]);

        int pi = i + 1;
        quickSortRec(array, low, pi - 1, cmp);
        quickSortRec(array, pi + 1, high, cmp);
    }
}

void quickSort(precipitation* array[], int size, CompareFunc cmp) {
    if (size > 1) {
        quickSortRec(array, 0, size - 1, cmp);
    }
}
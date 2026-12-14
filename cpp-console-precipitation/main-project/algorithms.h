#pragma once
#include "precipitation.h"

typedef bool (*CheckFunc)(precipitation* element);

typedef int (*CompareFunc)(const precipitation* a, const precipitation* b);

typedef void (*SortFunc)(precipitation* array[], int size, CompareFunc cmp);

precipitation** filterData(
    precipitation* array[],
    int size,
    bool (*check)(precipitation* element),
    int& result_size
);

bool checkRain(precipitation* element);           
bool checkAmountLessThan1_5(precipitation* element); 

int compareByAmount(const precipitation* a, const precipitation* b);      
int compareByCharMonthDay(const precipitation* a, const precipitation* b); 

void shakerSort(precipitation* array[], int size, CompareFunc cmp); 
void quickSort(precipitation* array[], int size, CompareFunc cmp); 
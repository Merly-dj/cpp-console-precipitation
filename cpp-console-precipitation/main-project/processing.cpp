#include "processing.h"

void calculateMonthPrecipitation(precipitation* array[], int size, int month, double& total)
{
    total = 0.0;
    for (int i = 0; i < size; i++) {
        if (array[i]->month == month) {
            total += array[i]->amount;
        }
    }
}
#pragma once

#include "constants.h"

struct precipitation
{
    int day;
    int month;
    double amount;
    char characteristic[MAX_STRING_SIZE]; // Берем размер из constants.h
};
#ifndef QUICKSORT_H
#define QUICKSORT_H

#include <string>
#include "Entry.h"
using namespace std;


class QuickSort
{
    private:
        static int partition(Entry* array[], int min, int max);
        static void swap(Entry* array[], int left, int right);
    public:
        static void quick_sort(Entry* array[], int min, int max);  
};

#endif
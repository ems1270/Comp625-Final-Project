#ifndef QUICKSORT_H
#define QUICKSORT_H
#include <string>
#include "ResizableArray.h"

using namespace std;

class QuickSort
{
    private:
        static int partition(ResizableArray array[], int min, int max);
        static void swap(ResizableArray array[], int left, int right);
    public:
        static void quick_sort(ResizableArray array[], int min, int max);  
};

#endif
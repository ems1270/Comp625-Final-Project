#include "QuickSort.h"

//This was code from one of your lectures that was written down
//saved alot of time
void QuickSort::quick_sort(Entry* array[], int min, int max)
{
    int pivot;
    if (min < max)
    {
        pivot = partition(array, min, max);
        quick_sort(array, min, pivot - 1);
        quick_sort(array, pivot + 1, max);
    }
}

int QuickSort::partition(Entry* array[], int min, int max)
    {
        string partitionValue = array[min]->getCatagory();
        int left = min;
        int right = max;
        while (left < right)
        {
            while (array[left]->getCatagory() <= partitionValue && left < right)
                left++;
            while (array[right]->getCatagory() > partitionValue)
                right--;

            if (left < right)
                swap(array, left, right);
        }
        swap(array, min, right);
        return right;
    }

void QuickSort::swap(Entry* array[], int left, int right)
{
    Entry* temp = array[left];
    array[left] = array[right];
    array[right] = temp;
}
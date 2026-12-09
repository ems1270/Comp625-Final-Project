#include "QuickSort.h"

//This was code from one of your lectures that was written down
//saved alot of time
void QuickSort::quick_sort(ResizableArray array[], int min, int max)
{
    int pivot;
    if (min < max)
    {
        pivot = partition(array, index, min, max);
        quick_sort(array, index, min, pivot - 1);
        quick_sort(array, index, pivot + 1, max);
    }
}

int QuickSort::partition(ResizableArray array[], ResizableArray index[], int min, int max)
    {
        string partitionValue = Language::lowercase(array[min].ResizableArray);
        int left = min;
        int right = max;
        while (left < right)
        {
            while (Language::lowercase(array[left].ResizableArray) <= partitionValue && left < right)
                left++;
            while (Language::lowercase(array[right].ResizableArray) > partitionValue)
                right--;

            if (left < right)
                swap(array, index, left, right);
        }
        swap(array, index, min, right);
        return right;
    }

void QuickSort::swap(ResizableArray array[], ResizableArray index[], int left, int right)
{
    ResizableArray temp = array[left];
    array[left] = array[right];
    array[right] = temp;

    //updates the indexes of the other array, by adding or subtracting
    //the amount the object has moved
    index[array[left].index].index -= right - left;
    index[array[right].index].index += right - left;
}
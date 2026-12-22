#include "ResizableArray.h"
#include "Entry.h"
#include "QuickSort.h"

// AI assisted, due to lack of experience with templates
#include <string>
#include <iostream>

//constructor, where if no size is given it auto sets to 1
template <typename T>
ResizableArray<T>::ResizableArray(int size)
    : array(nullptr), size(size > 0 ? size : 1), num_of_entries(0)
{
    array = new T*[this->size]();
}

// adds to the end of the array
template <typename T>
void ResizableArray<T>::append(T* data)
{
    if (num_of_entries == size)
    {
        resize();
    }

    array[num_of_entries++] = data;
}

//if the array is full, this doubles the size and adds everything to the new array
template <typename T>
void ResizableArray<T>::resize()
{
    const int new_size = size * 2;
    T** new_array = new T*[new_size]();

    for (int idx = 0; idx < num_of_entries; ++idx)
    {
        new_array[idx] = array[idx];
    }

    delete[] array;
    array = new_array;
    size = new_size;
}

template <typename T>
int ResizableArray<T>::getSize()
{
    return size;
}

template <typename T>
int ResizableArray<T>::entryCount()
{
    return num_of_entries;
}

template <typename T>
T** ResizableArray<T>::getIndex(int idx)
{
    if (idx < 0 || idx >= num_of_entries)
    {
        return nullptr;
    }
    return &array[idx];
}

template <typename T>
bool ResizableArray<T>::setIndex(int idx, T* data)
{
    if (idx < 0 || idx >= num_of_entries)
    {
        return false;
    }
    array[idx] = data;
    return true;
}

template <typename T>
T** ResizableArray<T>::find(T* data)
{
    for (int idx = 0; idx < num_of_entries; ++idx)
    {
        if (data == array[idx])
        {
            return &array[idx];
        }
    }
    return nullptr;
}

template<>
int** ResizableArray<int>::find(int* data)
{
    if (data == nullptr)
    {
        return nullptr;
    }

    for (int idx = 0; idx < num_of_entries; ++idx)
    {
        if (*data == *array[idx])
        {
            return &array[idx];
        }
    }
    return nullptr;
}

template<typename T>
T** ResizableArray<T>::getArray()
{
    return array;
}

template<>
void ResizableArray<Entry>::print()
{
    for (int idx = 0; idx < num_of_entries; ++idx)
    {
        cout << "Entry " << idx + 1 << ": " << array[idx]->getCatagory() << endl;
    }
}

// becuase there is entry arrays, there needed to be a way to add nodes to that entry
template<>
void ResizableArray<Entry>::addNode(Node* node, string search_term)
{
    for (int idx = 0; idx < num_of_entries; idx++)
    {
        Entry* entry = *getIndex(idx);
        if (entry->getCatagory() == search_term)
        {   
            // cout << "added node existing title -> " << search_term << endl;
            entry->addPointer(node);
            return;
        }
    }

    // cout << "added node to a new title -> " << search_term << endl;
    //adds new entry cause doesnt exist
    Entry* entry = new Entry(search_term);
    entry->addPointer(node);
    append(entry);
    return;
}

//can only be used by entry types
template <>
void ResizableArray<Entry>::sort()
{
    QuickSort::quick_sort(array, 0, num_of_entries - 1);
}


//just prints pointer i think
template<typename T>
void ResizableArray<T>::printItems()
{
    for (int idx = 0; idx < num_of_entries; idx++)
        cout << getIndex(idx) << endl;
}

template<>
void ResizableArray<Entry>::printItems()
{
    for (int idx = 0; idx < num_of_entries; idx++)
    {
        Entry* entry = *getIndex(idx);
        ResizableArray<Node>* array = entry->getArray();

        cout << "\nCatagory: " << entry->getCatagory() << endl;
        // for (int i = 0; i < array->entryCount(); i++)
        // {
        //     Node* movie = *array->getIndex(i);
        //     movie->printInfo();
        // }
    }
}

template<>
void ResizableArray<Node>::printItems()
{
    for (int idx = 0; idx < num_of_entries; idx++)
    {
        Node* node = *getIndex(idx);
        node->printInfo();
    }
}

template class ResizableArray<Entry>;
template class ResizableArray<Node>;
template class ResizableArray<int>;
#include "ResizableArray.h"
#include "Entry.h"

// AI assisted, due to lack of experience with templates
#include <algorithm>
#include <string>
#include <iostream>

template <typename T>
bool sortBefore(T* left, T* right)
{
    return *left < *right;
}

template <>
bool sortBefore<Entry>(Entry* left, Entry* right)
{
    return left->getCatagory() < right->getCatagory();
}

template <>
bool sortBefore<Node>(Node* left, Node* right)
{
    return left->getTitle() < right->getTitle();
}

template <typename T>
ResizableArray<T>::ResizableArray(int size)
    : array(nullptr), size(size > 0 ? size : 1), num_of_entries(0)
{
    array = new T*[this->size]();
}

template <typename T>
void ResizableArray<T>::append(T* data)
{
    if (num_of_entries == size)
    {
        resize();
    }

    array[num_of_entries++] = data;
}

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
void ResizableArray<T>::sort()
{
    std::stable_sort(array, array + num_of_entries, [](T* left, T* right)
    {
        if (left == nullptr)
        {
            return false;
        }
        if (right == nullptr)
        {
            return true;
        }
        return sortBefore<T>(left, right);
    });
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
        for (int i = 0; i < array->entryCount(); i++)
        {
            Node* movie = *array->getIndex(i);
            movie->printInfo();
        }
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
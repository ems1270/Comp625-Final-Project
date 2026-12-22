#ifndef RESIZEABLEARRAY_H
#define RESIZEABLEARRAY_H

#include "Node.h"

template <typename T> 
class ResizableArray
{
    private:
        T** array;
        int size;
        int num_of_entries;

        void resize();

    public:
        ResizableArray(int size = 1);
        void append(T* data);
        
        int getSize();
        int entryCount();

        void sort();

        T** getIndex(int idx);
        bool setIndex(int idx, T* data);
        T** find(T* data);

        T** getArray();

        void print();
        void addNode(Node* node, string search_term);
        void printItems();
        
};

#endif
#ifndef RESIZEABLEARRAY_H
#define RESIZEABLEARRAY_H

using namespace std;

template <typename T> 
class ResizableArray
{
    private:
        T*[] array = NULL;
        int size;
        int num_of_entries;

        void resize();

    public:
        ResizableArray(int size = 1);
        void append(T* data);
        
        int size();
        int entryCount();

        T* getIndex(int idx);
        T* find(T* data);
};

#endif
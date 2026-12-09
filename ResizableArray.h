#ifndef RESIZEABLEARRAY_H
#define RESIZEABLEARRAY_H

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

        T** getIndex(int idx);
        T** find(T* data);

        void print()

};

#endif
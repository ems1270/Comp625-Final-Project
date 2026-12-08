#ifndef ENTRY_H
#define ENTRY_H

#include <string>
#include <ResizableArray.h>
#include <Node.h>
using namespace std;

class Entry
{
    private:
        string catagory;
        string name;
        ResizableArray<Node>* pointer_array = new ResizableArray<Node>();
        
    public:
        Entry(string catagory = NULL);

        string getCatagory();
        void setCatagory(string catagory);
        
        void addPointer(Node* node);
        ResizableArray<Node>* getArray();
};

#endif
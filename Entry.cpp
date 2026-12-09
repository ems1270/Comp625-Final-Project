#include "Entry.h"
#include <strings.h>

Entry::Entry(string catagory)
{
    Entry::catagory = catagory;
}

string Entry::getCatagory()
{
    return catagory;
}

void Entry::setCatagory(string catagory)
{
    Entry::catagory = catagory;
}

void Entry::addPointer(Node* node)
{
    pointer_array->append(node);
}

ResizableArray<Node>* Entry::getArray()
{
    return pointer_array;
}
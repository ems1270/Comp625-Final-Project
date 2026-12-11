#ifndef DATABASE_H
#define DATABASE_H

#include "LinkedList.h"
#include "ResizableArray.h"
#include "Entry.h"
#include "Node.h"

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Database
{
    private:
        LinkedList* movies = new LinkedList();
        ResizableArray<Entry>* titles = new ResizableArray<Entry>();
        ResizableArray<Entry>* actors = new ResizableArray<Entry>();
        ResizableArray<Entry>* directors = new ResizableArray<Entry>();
        ResizableArray<Entry>* years = new ResizableArray<Entry>();

        ResizableArray<int>* loaded_databases = new ResizableArray<int>();

        void initData(string filename = "");
        void titleSearch();
        Node* directorSearch(string name);
        Node* yearSearch(string year);
        Node* actorSearch(string actor);

        ResizableArray<Node>* prefixSearch(string item, ResizableArray<Entry>* array);

    public:
        void run();
};

#endif
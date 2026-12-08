#ifndef DATABASE_H
#define DATABASE_H

#include "LinkedList.h"
#include "ResizableArray.h"
#include "Node.h"

#include <string>


using namespace std;

class Database
{
    private:
        LinkedList* movies = new LinkedList();
        ResizableArray<Node>* actors = new ResizableArray<Node>();
        ResizableArray<Node>* directors = new ResizableArray<Node>();
        ResizableArray<Node>* years = new ResizableArray<Node>();

        ResizableArray<string>* loaded_databases = new ResizableArray<string>();
        ResizableArray<ResizableArray<Node>>* test = new ResizableArray<ResizableArray<Node>>();

        void run();

        bool initData(string file_name);
        Node* titleSearch(string title);
        Node* directorSearch(string name);
        Node* yearSearch(string year);
        Node* actorSearch(string actor);

        Node* prefixSearch(string item, ResizableArray<Node>* array);

    public:

};

#endif
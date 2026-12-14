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

        void searchMenu(bool check_out_mode = true);
        void initData(string filename = "");
        void Search(string search_term, bool check_out_mode = true);
        void selectMovies(ResizableArray<Node>* array, bool check_out_mode = true);
        void checkOut(Node* movie);

        ResizableArray<Node>* prefixSearch(string item, ResizableArray<Entry>* array, bool skip_checked_out_movies = true);

    public:
        void run();
};

#endif
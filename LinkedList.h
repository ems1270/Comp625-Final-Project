#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Node.h"
#include <string>
#include <iostream>

using namespace std;

class LinkedList
{
    private:
        Node* head;
        Node* tail;
        int length;
        
    public:
        Node* getHead();
        void setHead(Node* node);

        Node* getTail();
        void setTail(Node* node);

        Node* addNode(
            string title = "", 
            string director = "", 
            string year = "", 
            int actor_amount = 0, 
            string* actor_array = nullptr, 
            bool checked_out = false, 
            string user_id = "", 
            string date = "");

        Node* getIndex(int idx);
        // Node* findData(string data);

        int getLength();
        void print();
};  

#endif
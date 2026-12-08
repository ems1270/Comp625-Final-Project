#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Node.h"
#include <string>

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

        void addNode(
            string* title = NULL, 
            string* director = NULL, 
            string* year = NULL, 
            int* actor_amount = NULL, 
            string* actor_array = NULL, 
            bool checked_out = false, 
            string* user_id = NULL, 
            string* date = NULL);

        Node* getIndex(int idx);
        Node* findData(string data);
};  

#endif
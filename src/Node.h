#ifndef NODE_H
#define NODE_H

#include <string>
using namespace std;

class Node
{
    private:
        Node* next;
        Node* prev;

        string* title;
        string* director;
        string* year;
        
        int* actor_amout;
        string* actors = NULL;

        bool checked_out;
        string* user_id;
        string* check_out_date;
        
    public:
        Node(
            string* title = NULL, 
            string* director = NULL, 
            string* year = NULL, 
            int* actor_amount = NULL, 
            string* actor_array = NULL, 
            bool checked_out = false, 
            string* user_id = NULL, 
            string* date = NULL
        );

        Node* getNext();
        void setNext(Node* node);

        Node* getPrev();
        void setPrev(Node* node);

        string* getTitle();
        void setTitle(string title);
        
        string getDirector();
        void setDirector(string director);
        
        int getActorAmount();
        void setActorAmount(int num);
        
        string* getActorArray();
        void addActor(string name);

        void checkOut(string user_id, string date);
        void checkIn();
};

#endif
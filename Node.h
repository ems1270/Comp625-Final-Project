#ifndef NODE_H
#define NODE_H

#include <string>
#include <iostream>
using namespace std;

class Node
{
    private:
        Node* next = nullptr;
        Node* prev = nullptr;

        string title;
        string director;
        string year;
        
        int max_actor_amount;
        int curr_actor_amount;
        string* actor_array = nullptr;

        bool checked_out;
        string user_id;
        string check_out_date;
        
    public:
        Node(
            string title = "", 
            string director = "", 
            string year = "", 
            int actor_amount = 0, 
            string* actor_array = nullptr, 
            bool checked_out = false, 
            string user_id = "", 
            string date = ""
        );

        Node* getNext();
        void setNext(Node* node);

        Node* getPrev();
        void setPrev(Node* node);

        string getTitle();
        void setTitle(string title);
        
        string getDirector();
        void setDirector(string director);

        string getYear();
        void setYear(string year);
        
        int getActorAmount();
        void setActorAmount(int num);
        
        string* getActorArray();
        void addActor(string name);

        void checkOut(string user_id, string date);
        void checkIn();

        string getUserId();
        string getCheckOutDate();

        bool isCheckedOut();

        void printInfo();
};

#endif
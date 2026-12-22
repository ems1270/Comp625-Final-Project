#include "Node.h"
#include <strings.h>

// Constructor for node, sets all attribues
Node::Node(
    string title, 
    string director, 
    string year, 
    int actor_amount, 
    string* actor_array, 
    bool checked_out, 
    string user_id, 
    string date)
{
    Node::title = title;
    Node::director = director;
    Node::year = year;
    Node::max_actor_amount = actor_amount;
    if (actor_amount <= 0)
        Node::actor_array = new string[actor_amount];
    else
    {
        Node::actor_array = actor_array;
        Node::curr_actor_amount = actor_amount;
    }
    Node::checked_out = checked_out; 
    Node::user_id = user_id;
    Node::check_out_date = date;
}

Node* Node::getNext()
{
    return next;
}

void Node::setNext(Node* node)
{
    next = node;
}

Node* Node::getPrev()
{
    return prev;
}

void Node::setPrev(Node* node)
{
    prev = node;
}

string Node::getTitle()
{
    return title;
}

void Node::setTitle(string title)
{
    Node::title = title;
    return;
}

string Node::getDirector()
{
    return director;
}

void Node::setDirector(string director)
{
    Node::director = director;
    return;
}

string Node::getYear()
{
    return year;
}

void Node::setYear(string year)
{
    Node::year = year;
    return;
}

int Node::getActorAmount()
{
    return max_actor_amount;
}

void Node::setActorAmount(int num)
{
    Node::max_actor_amount = num;
    return;
}

string* Node::getActorArray()
{
    return actor_array;
}

//adds actor, tho is never used in the code
void Node::addActor(string name)
{
    if (actor_array == NULL)
    {
        actor_array = new string[1];
        ++curr_actor_amount;
    }

    return;
}


void Node::checkOut(string user_id, string date)
{
    if(checked_out)
        return;
    
    checked_out = true;
    Node::user_id = user_id;
    Node::check_out_date = date; 
    return;
}

void Node::checkIn()
{
    checked_out = false;
    Node::user_id = "";
    Node::check_out_date = ""; 
    return;
}

string Node::getUserId()
{
    if (checked_out)
        return user_id;
    return "";
}

string Node::getCheckOutDate()
{
    if (checked_out)
        return check_out_date;
    return "";
}

bool Node::isCheckedOut()
{
    return checked_out;
}

//prints to the screen all attribues of the node
void Node::printInfo()
{
    std::cout << std::boolalpha; 
    cout << "\nTitle: " << title << endl;
    cout << "Director: " << director << endl;
    cout << "Year: " << year << endl;
    cout << "Actor Amount: " << curr_actor_amount << endl;
    for (int idx = 0; idx < curr_actor_amount; idx++)
        cout << "Actor #" << idx+1 << ": " << actor_array[idx] << endl;
    cout << "Checked out: " << checked_out << endl;
    if (checked_out)
    {
        cout << "User Id: " << user_id << endl;
        cout << "Check out Date: " << check_out_date << endl;
    }
    std::cout << std::noboolalpha; 
    return;
}
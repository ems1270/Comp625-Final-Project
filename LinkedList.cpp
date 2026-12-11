#include "LinkedList.h"
#include <strings.h>

Node* LinkedList::getHead()
{
    return head;
}

void LinkedList::setHead(Node* node)
{
    head = node;
    return;
}

Node* LinkedList::getTail()
{
    return tail;
}

void LinkedList::setTail(Node* node)
{
    tail = node;
    return;
}

Node* LinkedList::addNode(
    string title, 
    string director, 
    string year, 
    int actor_amount, 
    string* actor_array, 
    bool checked_out, 
    string user_id, 
    string date)
{
    Node* node = new Node(title, director, year, actor_amount, actor_array, checked_out, user_id, date);
    if (head == nullptr)
    {
        head = node;
        tail = node;
    }
    else if (node->getTitle() < head->getTitle())
    {
        // cout << "Adding " << node->getTitle() << " to the head of the list" << endl;
        node->setNext(head);
        head->setPrev(node);
        head = node;
    }
    else if (node->getTitle() > tail->getTitle())
    {
        // cout << "Adding " << node->getTitle() << " to the tail of the list" << endl;
        node->setPrev(tail);
        tail->setNext(node);
        tail = node;
    }
    else
    {
        Node* prt_node = head->getNext();
        while (prt_node != nullptr)
        {
            if(node->getTitle() < prt_node->getTitle())
            {
                prt_node->getPrev()->setNext(node);
                node->setPrev(prt_node->getPrev());

                node->setNext(prt_node);
                prt_node->setPrev(node);
                // cout << "Adding " << node->getTitle() << " to the middle of the list" << endl;
                break;
            }
            prt_node = prt_node->getNext();
        }
    }
    length++;
    return node;
}

Node* LinkedList::getIndex(int idx)
{
    if (idx < 0 || idx >= length)
    {
        return nullptr;
    }
    Node* node = head;
    for (int i = 0; i < idx; ++i)
    {
        node = node->getNext();
    }
    return node;
}

// Node* LinkedList::findData(string data)
// {
//     return;
// }

int LinkedList::getLength()
{
    return length;
}

void LinkedList::print()
{
    Node* node = head;
    while (node != nullptr)
    {
        cout<<node->getTitle() <<endl;
        node = node->getNext();
    }
    cout << "There are " << length << " Movies\n" << endl;
}


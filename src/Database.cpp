#include "Database.h"
#include <strings.h>

void Database::run()
{
    cout <<"\t------------\n\tDatabase.exe\n\t------------" << endl;

    while(true)
    {
        cout << "Welcome to the Movie Database System, what would you like to do?" << endl
            << "1) Check in or out" << endl
            << "2) Search for a Movie" << endl
            << "3) Enter a New Database" << endl
            << "0) Exit" << endl;

    }
}

bool Database::initData(string filename)
{
    return;
}

Node* Database::titleSearch(string name)
{
    return;
}

Node* Database::directorSearch(string name)
{
    return;
}

Node* Database::yearSearch(string name)
{
    return;
}

Node* Database::actorSearch(string name)
{
    return;
}

Node* Database::prefixSearch(string item, ResizableArray* array)
{
    return;
}
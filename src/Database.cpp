#include "Database.h"
#include <strings.h>

void Database::run()
{
    cout <<"\t------------\n\tDatabase.exe\n\t------------" << endl;

    while(true)
    {
        string user_input;
        cout << "Welcome to the Movie Database System, what would you like to do?" << endl
            << "1) Check in or out" << endl
            << "2) Search for a Movie" << endl
            << "3) Enter a New Database" << endl
            << "0) Exit" << endl
            << "> " << endl; 
        getline(cin, user_input);

        switch (user_input)
        {
        case "1":
            // Check in or out
            break;
        case "2":
            //AHH
            break;
        case "3":
            initData();
        default:
            break;
        }
    }
}

void Database::initData()
{
    fstream file;
    string filename;

    cout << "What file would you like to read? \n > ";
    getline(cin, filename);
    file.open(filename.c_str());

    if (!file)
    {
        cout << "Database could not be loaded" << endl;
        return;
    }
    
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
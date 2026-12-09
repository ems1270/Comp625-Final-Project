#include "Database.h"
#include <strings.h>

void Database::run()
{
    bool cont_run = true;
    cout <<"\t------------\n\tDatabase.exe\n\t------------" << endl;

    while(cont_run)
    {
        string user_input;
        cout << "Welcome to the Movie Database System, what would you like to do?" << endl
            << "1) Check in or out" << endl
            << "2) Search for a Movie" << endl
            << "3) Enter a New Database" << endl
            << "0) Exit" << endl
            << "> "; 
        getline(cin, user_input);

        switch (user_input[0])
        {
        case '1':
            // Check in
            break;
        case '2':
            // Check in
            break;
        case '3':
            initData("VideoDB1.txt");
            break;
        case '0':
            cont_run = false;
            break;
        default:
            cout << "Incorrect input, Please Try Again" << endl;
            break;
        }

        
    }
}

void Database::initData(string filename)
{
    fstream file;
    string title, director, year, movement, date, user_id;
    string* actor_array;  
    int DB_ID, movie_count, actor_count;

    if (filename == "")
    {
        cout << "\nWhat file would you like to read? \n> ";
        getline(cin, filename);
        file.open(filename.c_str());
    }
    else
        file.open(filename.c_str());
    
    if (!file.is_open())
    {
        cout << "Database could not be loaded\n" << endl;
        return;
    }
    file >> movie_count;
    file >> DB_ID;

    cout << movie_count << " Movies Found in Database " << DB_ID << endl;

    if (loaded_databases->find(&DB_ID) != nullptr)
    {
        cout << "Database Already Loaded\n" << endl;
        return;
    }    

    loaded_databases->append(&DB_ID);

    for (int idx = 0; idx < movie_count; idx++)
    {
        file >> title;
        file >> director;
        file >> year;
        file >> actor_count;

        actor_array = new string[actor_count];
        for (int i = 0; i < actor_count; i++)
            file >> actor_array[i];

        file >> movement;

        Node* node = movies->addNode(title, director, year, actor_count, actor_array);
        
        // Entry* entry = new Entry(title);
        // entry->addPointer(node);
        // entries->append(entry);

        if (movement == "out")
        {
            file >> user_id;
            file >> date;
            node->checkOut(user_id, date);
        }
        else
            node->checkIn();
    }

    cout << "Database Loaded Properly\n" << endl;
    movies->print();
    return;
}


// Node* Database::titleSearch(string name)
// {
//     return;
// }

// Node* Database::directorSearch(string name)
// {
//     return;
// }

// Node* Database::yearSearch(string name)
// {
//     return;
// }

// Node* Database::actorSearch(string name)
// {
//     return;
// }

// Node* Database::prefixSearch(string item, ResizableArray* array)
// {
    
// }
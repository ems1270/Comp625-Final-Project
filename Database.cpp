#include "Database.h"
#include <strings.h>

void Database::run()
{
    initData("VideoDB1.txt");
    initData("VideoDB2.txt");

    bool cont_run = true;
    cout <<"\n\t------------\n\tDatabase.exe\n\t------------" << endl;

    while(cont_run)
    {
        string user_input;
        cout << "\nWelcome to the Movie Database System, what would you like to do?" << endl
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
            titleSearch();
            break;
        case '3':
            initData();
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
    int DB_ID, movie_count, actor_amount;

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

    if (loaded_databases->find(&DB_ID) != nullptr)
    {
        cout << "Database #" << DB_ID << " Already Loaded\n" << endl;
        return;
    }

    loaded_databases->append(new int(DB_ID));

    for (int idx = 0; idx < movie_count; idx++)
    {
        file >> title;
        file >> director;
        file >> year;
        file >> actor_amount;

        actor_array = new string[actor_amount];
        for (int i = 0; i < actor_amount; i++)
        {
            file >> actor_array[i];
        }

        file >> movement;

        Node* node = movies->addNode(title, director, year, actor_amount, actor_array);
        
        if (movement == "out")
        {
            file >> user_id;
            file >> date;
            node->checkOut(user_id, date);
        }
        
        titles->addNode(node, title);
        directors->addNode(node, director);
        years->addNode(node, year);
        for (int i = 0; i < actor_amount; i++)
        {
            actors->addNode(node, actor_array[i]);
        }
    }

    cout << "Database Loaded Properly\n" << endl;
    return;
}


void Database::titleSearch()
{
    string name;
    ResizableArray<Node>* found_titles;
    cout << "Enter the Title you would like to search for ('.' to exit):\n> ";
    while(true)
    {
        getline(cin, name);
        if (name == ".")
            break;
        found_titles = prefixSearch(name, titles);
        found_titles->printItems();

    }
    return;
}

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

ResizableArray<Node>* Database::prefixSearch(string item, ResizableArray<Entry>* array)
{
    ResizableArray<Node>* found_items = new ResizableArray<Node>();
    for(int idx = 0; idx < item.length(); idx++)
    {
        string prefix = item.substr(0, idx);
        for (int i = 0; i < array->entryCount(); i++)
        {
            Entry* entry = *array->getIndex(i);
            string prefixed_lookup = entry->getCatagory().substr(0,idx);
            if (strcasecmp(prefix.c_str(), prefixed_lookup.c_str()) == 0)
            {
                ResizableArray<Node>* node_array = entry->getArray();
                for (int pos = 0; pos < node_array->entryCount(); pos++)
                {
                    Node* node = *node_array->getIndex(pos);
                    found_items->append(node);
                }
            }
        }

    }
    return found_items;
}
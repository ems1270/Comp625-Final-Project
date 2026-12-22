#include "Database.h"
#include <strings.h>

// Main loop, handles initial user input and menu display
void Database::run()
{
    bool cont_run = true;

    while(cont_run)
    {
        string user_input;
        cout <<"\n\t------------\n\tDatabase.exe\n\t------------" << endl;
        cout << "\nWelcome to the Movie Database System, what would you like to do?" << endl
            << "1) Check out" << endl
            << "2) Check in" << endl
            << "3) Search for a Movie" << endl
            << "4) Enter a New Database" << endl
            << "0) Exit" << endl
            << "> "; 
        getline(cin, user_input);

        switch (user_input[0])
        {
        case '1':
            searchMenu(true);
            break;
        case '2':
            searchMenu(false, true);
            break;
        case '3':
            searchMenu();
            break;
        case '4':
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

//Asks user what item they want to search for
// Takes in if it will be to check in or out
void Database::searchMenu(bool check_out_mode, bool check_in_mode)
{
    bool cont_run = true;
    while(cont_run)
    {
        string user_input;
        cout << "\nHow would you like so Search?" << endl
            << "1) Titles" << endl
            << "2) Directors" << endl
            << "3) Year" << endl
            << "4) Actor" << endl
            << "0) Exit" << endl
            << "> "; 
        getline(cin, user_input);

        switch (user_input[0])
        {
        case '1':
            Search("Title", check_out_mode, check_in_mode);
            return;
        case '2':
            Search("Director", check_out_mode, check_in_mode);
            return;
        case '3':
            Search("Year", check_out_mode, check_in_mode);
            return;
        case '4':
            Search("Actor", check_out_mode, check_in_mode);
            return;
        case '0':
            cont_run = false;
            break;
        default:
            cout << "Incorrect input, Please Try Again" << endl;
            break;
        }
    }
}

// Initializes Data, prompts user for the file, and loads it into the linked list
// Additionally adds to all the sub arrays and sorts those arrays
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
    titles->sort();
    directors->sort();
    years->sort();
    actors->sort();

    cout << "Database Loaded Properly\n" << endl;
    return;
}

// Inpropper name but this is the search entry portion, where it will use Prefix Search
// on the chosen array. Then will send the result to the movie selection menu
void Database::Search(string search_term, bool check_out_mode, bool check_in_mode)
{
    string name;
    ResizableArray<Node>* found_movies;
    while(true)
    {
        cout << "\nEnter the " << search_term << " you would like to search for ('.' to exit):\n> ";
        getline(cin, name);
        if (name == ".")
            break;
        
        if (search_term == "Title")
            found_movies = prefixSearch(name, titles, check_out_mode, check_in_mode);
        else if (search_term == "Director")
            found_movies = prefixSearch(name, directors, check_out_mode, check_in_mode);
        else if (search_term == "Year")
            found_movies = prefixSearch(name, years, check_out_mode, check_in_mode);
        else if (search_term == "Actor")
            found_movies = prefixSearch(name, actors, check_out_mode, check_in_mode);

        if (found_movies->entryCount() == 0)
        {
            cout << "Nothing was found from that search." << endl;
        }
        else
        {
            selectMovies(found_movies, check_out_mode, check_in_mode);
            return;
        }

    }
    return;
}

// The prefix search of the resizable arrays. This does a prefix search on every item in the array
// this is to populate the selection menu. It additionnaly can filter out checked in vs checked out
// this is used for the different user options, aka check in or check out.
ResizableArray<Node>* Database::prefixSearch(string item, ResizableArray<Entry>* array, bool skip_checked_out_movies, bool skip_checked_in_movies)
{
    ResizableArray<Node>* found_items = new ResizableArray<Node>();
    for (int i = 0; i < array->entryCount(); i++)
    {
        Entry* entry = *array->getIndex(i);
        string prefixed_lookup = entry->getCatagory().substr(0,item.length());
        if (strcasecmp(item.c_str(), prefixed_lookup.c_str()) == 0)
        {
            ResizableArray<Node>* node_array = entry->getArray();
            for (int pos = 0; pos < node_array->entryCount(); pos++)
            {
                Node* node = *node_array->getIndex(pos);
                if (skip_checked_out_movies && node->isCheckedOut() || found_items->find(node) != nullptr || (skip_checked_in_movies && !node->isCheckedOut()))
                    continue;
                else
                    found_items->append(node);
            }
        }
    }
    return found_items;
}

// Here is where the selection menu prints out. Handles formatting the pages and selection
// prints out, currently 7 items, to the screen, and the user can choose one of those items
// or change page.
// if in checkout mode, it will send the selected movie to be checked out
// if in checkin mode, it calls the nodes check in method
void Database::selectMovies(ResizableArray<Node>* array, bool check_out_mode, bool check_in_mode)
{
    int page = 1, items_per_page = 7;
    int last_page = ((array->entryCount()-1) / items_per_page) + 1;
    while(true)
    {

        cout << "\nPage: " << page << " / " << last_page << endl;
        string user_input;
        cout << endl;
        for (int idx = 0; idx < items_per_page ; idx++)
        {
            int movie_index = idx + ((page-1) * items_per_page);
            if (movie_index <= array->entryCount()-1)
            {
                Node* node = *array->getIndex(movie_index);
                cout << movie_index + 1 << ") " << node->getTitle() << ", " << node->getDirector() << ", " << node->getYear();
                if (node->isCheckedOut() && ! check_out_mode)
                {
                    // Tab goes so far, so spaces will be done
                    cout << ". Checked Out by User: " << node->getUserId() << " on " << node->getCheckOutDate();
                }
                cout << endl;
            }
            else
                cout << endl; //keeps spacing
            
        }
        cout << "\nEnter '<' to go left, and '>' to go right. Or enter P# for a specific page. ('.' to Exit)" << endl;
        if (check_out_mode || check_in_mode)
            cout << "To select a Movie, enter the assosiated Number." << endl;
        cout << "> ";
        getline(cin, user_input);
        //this if else chain is horrid
        if (user_input == "<") //go left
        {
            if (page != 1)
                page -= 1;
        }
        else if (user_input == ">") //go right
        {
            if (page != last_page)
                page += 1;
        }
        else if ((user_input[0] == 'P' || user_input[0] == 'p')) //select page
        {
            int new_page = atoi(user_input.substr(1).c_str());
            if (new_page > 0 && new_page <= last_page)
                page = new_page;
            else
                cout << "Page out of range." << endl; 
        }
        else if (user_input == ".") //exit
        {
            return;
        }
        //selecting movie to checkout
        else if (check_out_mode && atoi(user_input.c_str()) <= array->entryCount() && atoi(user_input.c_str()) > 0) 
        {
            Node* movie = *array->getIndex(atoi(user_input.c_str())-1);
            checkOut(movie);
            return;
        }
        //selecting movie to check in
        else if (check_in_mode && atoi(user_input.c_str()) <= array->entryCount() && atoi(user_input.c_str()) > 0)
        {
            Node* movie = *array->getIndex(atoi(user_input.c_str())-1);
            movie->checkIn();
            cout << "\nChecked in " << movie->getTitle() << ", " << movie->getDirector() << ", " << movie->getYear() << endl;
            return;
        }
        else
            cout << "Invalid Input, Please try again" << endl;
    }
}

// This gathers the formatted information for checking out a movie, and checks out the movie
void Database::checkOut(Node* movie)
{
    string user_id, day, month, year;
    cout << "\nChecking out: " << movie->getTitle() << ", " << movie->getDirector() << ", " << movie->getYear() << endl;
    
    user_id = formattedUserInput("User ID", 4, 0, 9999);
    if (user_id.empty())
        return;
    month = formattedUserInput("Month", 2, 1, 12);
    if (month.empty())
        return;
    day = formattedUserInput("Day", 2, 1, 31);
    if (day.empty())
        return;
    year = formattedUserInput("Year", 2, 1, 99);
    if (day.empty())
        return;
    
    string date = month + "-" + day + "-" + year;
    movie->checkOut(user_id, date);
    cout << "\nChecked out " << movie->getTitle() << ", " << movie->getDirector() << ", " << movie->getYear() << endl;
    cout << "Under User: " << user_id << endl;
    cout << "On " << date << endl;
    return;
}

//this is what handles the formatting, if a input is invalid or too short it will fix it
// user id of 12, becomes 0012.
string Database::formattedUserInput(string type, int len, int min, int max)
{
    string user_input;
    while(true)
    {
        cout << "\nEnter the " << type << " (" << min << "-" << max << "), ('.' to Exit)\n> ";
        getline(cin, user_input);
        
        if (user_input == ".")
            return "";

        if (atoi(user_input.c_str()) < min || atoi(user_input.c_str()) > max || user_input.length() > len)
        {    
            cout << type << " is invalid, Please try Again" << endl;
            continue;
        }

        while (user_input.length() < len)
            user_input = "0" + user_input;
        return user_input;
    } 
}
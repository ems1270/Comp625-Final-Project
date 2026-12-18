#include "Database.h"
#include <strings.h>


void Database::run()
{
    initData("VideoDB1.txt");
    initData("VideoDB2.txt");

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
                cout << endl;
            
        }
        cout << "\nEnter '<' to go left, and '>' to go right. Or enter P# for a specific page. ('.' to Exit)" << endl;
        if (check_out_mode || check_in_mode)
            cout << "To select a Movie, enter the assosiated Number." << endl;
        cout << "> ";
        getline(cin, user_input);

        if (user_input == "<")
        {
            if (page != 1)
                page -= 1;
        }
        else if (user_input == ">")
        {
            if (page != last_page)
                page += 1;
        }
        else if ((user_input[0] == 'P' || user_input[0] == 'p'))
        {
            int new_page = atoi(user_input.substr(1).c_str());
            if (new_page > 0 && new_page <= last_page)
                page = new_page;
            else
                cout << "Page out of range." << endl; 
        }
        else if (user_input == ".")
        {
            return;
        }
        else if (check_out_mode && atoi(user_input.c_str()) <= array->entryCount() && atoi(user_input.c_str()) > 0)
        {
            Node* movie = *array->getIndex(atoi(user_input.c_str())-1);
            checkOut(movie);
            return;
        }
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

void Database::checkOut(Node* movie)
{
    string user_id, day, month, year;
    cout << "\nChecking out: " << movie->getTitle() << ", " << movie->getDirector() << ", " << movie->getYear() << endl;
    //so long just for a user if verification 
    bool user_id_valid, day_valid, month_valid, year_valid; //assume proper input unless found
    
    do
    {
        user_id_valid = true;
        cout << "\nEnter the User Id (4 Digit Number), ('.' to Exit)\n> ";
        getline(cin, user_id);
        if (user_id == ".")
        {
            return;
        }
        for(int idx = 0; idx < user_id.length(); idx++)
            if (user_id[idx] < 48 || user_id[idx] > 57) // checks ascii values
                user_id_valid = false;

        if (!user_id_valid || user_id.length() > 4)
        {
            cout << "User ID is invalid, Please try Again" << endl;
            continue;
        }

        while (user_id.length() < 4)
            user_id = "0" + user_id;
        
    } while (!user_id_valid);

    do
    {
        month_valid = true;
        cout << "\nEnter the Month (1-12), ('.' to Exit)\n> ";
        getline(cin, month);
        if (month == ".")
        {
            return;
        }
        if (atoi(month.c_str()) < 1 || atoi(month.c_str()) > 12)
            month_valid = false;
        
        if (!month_valid || month.length() > 2)
        {
            cout << "Month is invalid, Please try Again" << endl;
            continue;
        }

        while (month.length() < 2)
            month = "0" + month;
        
    } while (!month_valid);

    do
    {
        day_valid = true;
        cout << "\nEnter the Day (1-31), ('.' to Exit)\n> ";
        getline(cin, day);
        if (day == ".")
        {
            return;
        }
        if (atoi(day.c_str()) < 1 || atoi(day.c_str()) > 31)
            day_valid = false;

        if (!day_valid || day.length() > 2)
        {
            cout << "Day is invalid, Please try Again" << endl;
            continue;
        }

        while (day.length() < 2)
            day = "0" + day;
        
    } while (!day_valid);

    do
    {
        year_valid = true;
        cout << "\nEnter the Year (0-99), ('.' to Exit)\n> ";
        getline(cin, year);
        if (year == ".")
        {
            return;
        }

        if (atoi(year.c_str()) < 0 || atoi(year.c_str()) > 99)
            year_valid = false;

        if (!year_valid || year.length() > 2)
        {
            cout << "Year is invalid, Please try Again" << endl;
            continue;
        }

        while (year.length() < 2)
            year = "0" + year;
        
    } while (!year_valid);

    string date = month + "-" + day + "-" + year;
    movie->checkOut(user_id, date);
    cout << "\nChecked out " << movie->getTitle() << ", " << movie->getDirector() << ", " << movie->getYear() << endl;
    cout << "Under User: " << user_id << endl;
    cout << "On " << date << endl;
    return;
}
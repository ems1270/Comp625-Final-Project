#include "Database.h"
 
int main()
{ 
    Database *db = new Database(); 
    db->run(); 
    delete db; 
} 
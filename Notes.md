# Basic Requirements
## Overall
- System will load in unique database files, both on startup and runtime
    - File will have the amount of Titles, then the ID of the File
    - Each Entries looks like 
    ```
    Title Director Year (# of Actors) Actors
- Store each movie and their attributes in a sorted linked list
    - Store inputs into the Linked list for faster searching
- allow for items to be checked in or out
    - if an item is checked out, add a user id and a date.
- Allow searching via Title, Director, Year, and Actors


## Task 1
- Lookup Tittles, by **Name, Director, Year,** and **Starring Actors**
    - Numbered list of titles, due to multiples
- Searching with Prefix Search, (neglect to do this will remove 1 point)
    - Wildcard search (G*Lucas, prefixed by *), only allows 1 wildcard character, with prefix and suffix search gives 1/2 extra credit

## Task 2
- Project assumes that the database will reset, no need to worry about deletions
- Additionally there will be one master file, and smaller files will come in later

## Task 3
- Each item that is checked out will have a **4 Digit ID**, and a **Date** attached to it.
- System will print out, one per line, the **Title (Name, Director, Year)**, **User ID (4 Digit)**, and **Date (checkout date)**.

    ```
    Spider-Man, Sam-Raimi 2002
    1234
    10-28-05
## Task 4
- More files will need be read on runtime
- Each file will have an ID, and the system will ensure two files
- System should include a movie count, allowing for multiple of the same movie

## Task 5
- DO NOT TO AN ENTIRE LINEAR SEARCH ON THE ENTIRE DATABASE FOR **FULL NAME** OR **WILD CARD / PREFIX**, doing so will cause -3 points
- Instead there will be miltiple linked lists stored, (i.e.	you	need	to	create	separate	index	lists	that	point	into	
the	central	linked	list)
    - // Need to calrify if this is pointing from one segment of the array to the end, or another specific point. Or if it is neither
- "Hint:	store	each	entry	in	a	node	in	a	linked	list	and	then	keep	multiple	arrays	around,	
one	per	search	topic,	that	you	sort	and	then	do	a	linear search	on (exhaustive	only	for	
the	topic	key	not	the	entire	list)…each	array	entry	has	the	key	to	search	and	a	pointer back	to	the	node	in	the	linked	list	(talking	about	this	optimal strategy	is	optional	in	
design document.	If	you attempt	it,	you	must	describe	it	in	your	change document.)"

## Extra
- For another 1/2 bonus, add hashing to the searching on the above hint

## Example File
```
19 9876
The-Wizard-of-Oz Victor-Fleming 1939 1 Judy-Garland out 5432 11-19-10
The-Wizard-of-Oz Victor-Fleming 1939 1 Judy-Garland in
Star-Wars George-Lucas 1977 3 Harrison-Ford Mark-Hamill Carrie-Fisher in
Star-Wars George-Lucas 1977 3 Harrison-Ford Mark-Hamill Carrie-Fisher in
Star-Wars George-Lucas 1977 3 Harrison-Ford Mark-Hamill Carrie-Fisher in
The-Terminator James-Cameron 1984 1 Arnold-Schwarzenegger out 1234 11-23-10
The-Terminator James-Cameron 1984 1 Arnold-Schwarzenegger in
Spider-Man Sam-Raimi 2002 2 Tobey-Maguire Kirsten-Dunst in
Spider-Man Sam-Raimi 2002 2 Tobey-Maguire Kirsten-Dunst in
Spider-Man Sam-Raimi 2002 2 Tobey-Maguire Kirsten-Dunst out 1234 11-19-10
Spider-Man Sam-Raimi 2002 2 Tobey-Maguire Kirsten-Dunst in
Spider-Man-2 Sam-Raimi 2004 2 Tobey-Maguire Kirsten-Dunst in
Spider-Man-2 Sam-Raimi 2004 2 Tobey-Maguire Kirsten-Dunst in
Spider-Man-2 Sam-Raimi 2004 2 Tobey-Maguire Kirsten-Dunst in
Spider-Man-2 Sam-Raimi 2004 2 Tobey-Maguire Kirsten-Dunst in
Spider-Man-3 Sam-Raimi 2007 2 Tobey-Maguire Kirsten-Dunst in
Spider-Man-3 Sam-Raimi 2007 2 Tobey-Maguire Kirsten-Dunst out 5432 11-19-10
Spider-Man-3 Sam-Raimi 2007 2 Tobey-Maguire Kirsten-Dunst in
Spider-Man-3 Sam-Raimi 2007 2 Tobey-Maguire Kirsten-Dunst in
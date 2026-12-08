# Domain Model

```mermaid
classDiagram
    class Database{
        Movie's
        
    }

    class LinkedList{
        Nodes
    }

    class Node{
        title
        director
        year
        actors
    }


    LinkedList "1" -- "*" Node: Creates

```


# Project 2: Smart Campus Navigation and Facility Analytics System

main.cpp only sets things up, loads the four files in order (through DataLoader), and runs the menu.
DataLoader checks every record (field count, empty fields, ID format, unknown references, duplicates)
and prints a warning with the filename, line number, and reason for anything it rejects.

--------------------------------------------------------------------------------
# Member A: Facilities and Hash Table (Facility, HashTable)
--------------------------------------------------------------------------------
Hash function: the ID is trimmed and made uppercase first, then:
    hash = (hash * 31) + each character
    index = hash % capacity

Collision strategy: separate chaining. Each slot is a list, and IDs that land on the
same slot are added to that list. We picked it because the lists can grow, so there is
no limit on facilities and the table never gets full.

Collision count: +1 when an accepted ID goes into a slot that already has something.
Rejected duplicate IDs are not counted.

Capacity: 101 slots (prime number), set once in main.cpp (HASH_CAPACITY). The table cannot
fill up; lists just get longer. No resizing.

Name and category search: a simple scan through the facilities in file order (ignores
capitalization and outer spaces). ID search always uses the hash table, never a scan.

Category report: groups categories ignoring capitalization, keeps the first spelling,
and shows count and percent (one decimal). With no facilities it shows Total: 0 (no divide by zero).

--------------------------------------------------------------------------------
# Member B: Campus Graph and BFS (CampusGraph)
--------------------------------------------------------------------------------
Graph: adjacency list. Each building keeps its own list of neighbors in the order the
connections were added. We picked it because the campus has few connections per building,
so it uses less memory than a matrix and grows as needed.

Each connection is added to both buildings but counted once. Self-connections and
duplicate or reversed connections (A|B and B|A) are rejected.

BFS: one shared BFS function uses a queue and marks a building visited when it is added
to the queue. It is used for reachability, shortest path, and counting components.

Shortest path: BFS also saves the parent of each building. The path is rebuilt by walking
back from the destination. Since neighbors are checked in insertion order, ties go to
whichever neighbor was added first (Library to Gym goes through Student Union).

Connectivity report: total buildings, total connections, every building tied for highest
degree, isolated buildings (or None), and connected components (BFS from each unreached building).

--------------------------------------------------------------------------------
# Member C: Department Tree (DepartmentTree)
--------------------------------------------------------------------------------
General tree: each department has a parent pointer and a vector of children, so it can
have any number of children. The first department is the root. Children
stay in the order they were added.

Traversals:
    Preorder     visit the department, then its children
    Postorder    visit the children, then the department
    Level-order  uses a queue, one level at a time

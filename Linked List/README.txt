README.txt

Name: Tarun Balasubramaniam

About the Program:
This program is a simple doubly linked list. It uses a head pointer and a tail pointer to track nodes. 
It supports adding, removing, copying, moving, and checking elements in the list.

How to Compile:
g++ -std=c++11 -Wall -Wextra -Wpedantic main.cpp -o linkedlist

How to Run:
./linkedlist

Move Constructor:
It takes the head, tail, and size from the old list and gives them to the new list. 
It sets the old list's head and tail to nullptr and its size to 0.

Move Assignment Operator:
It checks to make sure the list is not assigning to itself.
It clears any existing nodes in the current list first. 
Then it takes the head, tail, and size from the other list and resets the other list to empty. 

Why Moving the List is O(1):
Moving the list only swaps or assigns three main values: head pointer, tail pointer, and size. 
It does not loop through or move each individual node, so the time stays the same no matter how big the list is.

Self-Move Assignment:
It checks if the memory address of the other list is the same as this list (if (this != &other)). 
If it is the same list, it does nothing and returns immediately.

Time Complexity:
- Constructor: O(1)
- Destructor: O(n)
- Copy Constructor: O(n)
- Move Constructor: O(1)
- Copy Assignment: O(n)
- Move Assignment: O(n) to delete old nodes, O(1) for transfer
- swap: O(1)
- empty: O(1)
- size: O(1)
- front: O(1)
- back: O(1)
- at: O(min(index, n - index))
- pushFront: O(1)
- pushBack: O(1)
- popFront: O(1)
- popBack: O(1)
- insert: O(min(index, n - index))
- erase: O(min(index, n - index))
- clear: O(n)
- print: O(n)

Testing Strategy:
main.cpp tests all basic operations like inserting, removing, and accessing elements. 
It uses MoveTracker to count copies and moves to make sure move semantics work. 
It tests edge cases like empty lists, single elements, moving from lists, and catching out_of_range exceptions.

Defects:
None.
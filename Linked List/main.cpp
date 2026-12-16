/*
* Author: Tarun Balasubramaniam
* Assignment Title: LinkedList
* Assignment Description: Testing LinkedList.h
* Due Date: 9/20/2026
* Date Created: 9/17/2026
* Date Last Modified: 9/19/2026
*/
#include <iostream>
#include <string>
#include <stdexcept>
#include "LinkedList.h"

struct MoveTracker {
    static int copyCount;
    static int moveCount;

    int value;

    MoveTracker() {
        value = 0;
    }

    MoveTracker(int v) {
        value = v;
    }

    MoveTracker(const MoveTracker& other) {
        value = other.value;
        copyCount = copyCount + 1;
    }

    MoveTracker(MoveTracker&& other) noexcept {
        value = other.value;
        other.value = 0;
        moveCount = moveCount + 1;
    }

    MoveTracker& operator=(const MoveTracker& other) {
        if (this != &other) {
            value = other.value;
            copyCount = copyCount + 1;
        }
        return *this;
    }

    MoveTracker& operator=(MoveTracker&& other) noexcept {
        if (this != &other) {
            value = other.value;
            other.value = 0;
            moveCount = moveCount + 1;
        }
        return *this;
    }
};

int MoveTracker::copyCount = 0;
int MoveTracker::moveCount = 0;

std::ostream& operator<<(std::ostream& os, const MoveTracker& mt) {
    os << mt.value;
    return os;
}

void printTest(const std::string& name, bool passed) {
    if (passed) {
        std::cout << "PASS: " << name << "\n";
    }
    else {
        std::cout << "FAIL: " << name << "\n";
    }
}

int main() {

    //1. Construction of an empty list
    {
        LinkedList<int> list;
        bool ok = (list.empty() == true && list.size() == 0);
        printTest("Construction of an empty list", ok);
    }

    //2. Insertion at the front
    {
        LinkedList<int> list;
        list.pushFront(10);
        list.pushFront(5);
        bool ok = (list.front() == 5 && list.size() == 2);
        printTest("Insertion at the front", ok);
    }

    //3. Insertion at the back
    {
        LinkedList<int> list;
        list.pushBack(10);
        list.pushBack(20);
        bool ok = (list.back() == 20 && list.size() == 2);
        printTest("Insertion at the back", ok);
    }

    //4. Insertion at the beginning, middle, and end
    {
        LinkedList<int> list;
        list.insert(0, 10); //beginning
        list.insert(1, 30); //end
        list.insert(1, 20); //middle -> [10, 20, 30]
        bool ok = (list.at(0) == 10 && list.at(1) == 20 && list.at(2) == 30);
        printTest("Insertion at the beginning, middle, and end", ok);
    }

    //5. Removal from the front
    {
        LinkedList<int> list;
        list.pushBack(10);
        list.pushBack(20);
        list.popFront();
        bool ok = (list.front() == 20 && list.size() == 1);
        printTest("Removal from the front", ok);
    }

    //6. Removal from the back
    {
        LinkedList<int> list;
        list.pushBack(10);
        list.pushBack(20);
        list.popBack();
        bool ok = (list.back() == 10 && list.size() == 1);
        printTest("Removal from the back", ok);
    }

    //7. Removal from the middle
    {
        LinkedList<int> list;
        list.pushBack(10);
        list.pushBack(20);
        list.pushBack(30);
        list.erase(1);
        bool ok = (list.at(0) == 10 && list.at(1) == 30 && list.size() == 2);
        printTest("Removal from the middle", ok);
    }

    //8. Access using front, back, and at
    {
        LinkedList<int> list;
        list.pushBack(100);
        list.pushBack(200);
        list.pushBack(300);
        bool ok = (list.front() == 100 && list.at(1) == 200 
            && list.back() == 300);
        printTest("Access using front, back, and at", ok);
    }

    //9. Forward ordering of values
    {
        LinkedList<int> list;
        list.pushBack(1);
        list.pushBack(2);
        list.pushBack(3);
        bool ok = (list.at(0) == 1 && list.at(1) == 2 && list.at(2) == 3);
        printTest("Forward ordering of values", ok);
    }

    //10. Correct behavior after removing the only element
    {
        LinkedList<int> list;
        list.pushBack(50);
        list.popFront();
        bool ok = (list.empty() == true && list.size() == 0);
        printTest("Correct behavior after removing the only element", ok);
    }

    //11. Deep-copy construction
    {
        LinkedList<int> a;
        a.pushBack(10);
        LinkedList<int> b(a);
        b.at(0) = 99; //change copy
        bool ok = (a.at(0) == 10 && b.at(0) == 99);
        printTest("Deep-copy construction", ok);
    }

    //12. Deep-copy assignment
    {
        LinkedList<int> a;
        a.pushBack(10);
        LinkedList<int> b;
        b = a;
        b.at(0) = 99; //change copy
        bool ok = (a.at(0) == 10 && b.at(0) == 99);
        printTest("Deep-copy assignment", ok);
    }

    //13. Copy self-assignment
    {
        LinkedList<int> list;
        list.pushBack(10);
        list = list;
        bool ok = (list.size() == 1 && list.front() == 10);
        printTest("Copy self-assignment", ok);
    }

    //14. Move construction
    {
        LinkedList<int> a;
        a.pushBack(10);
        LinkedList<int> b(std::move(a));
        bool ok = (b.size() == 1 && b.front() == 10 && a.empty() == true);
        printTest("Move construction", ok);
    }

    //15. Move assignment
    {
        LinkedList<int> a;
        a.pushBack(10);
        LinkedList<int> b;
        b = std::move(a);
        bool ok = (b.size() == 1 && b.front() == 10 && a.empty() == true);
        printTest("Move assignment", ok);
    }

    //16. Move self-assignment
    {
        LinkedList<int> list;
        list.pushBack(10);
        list = std::move(list);
        bool ok = (list.size() == 1 && list.front() == 10);
        printTest("Move self-assignment", ok);
    }

    //17. Reuse of an object after it has been moved from
    {
        LinkedList<int> a;
        a.pushBack(10);
        LinkedList<int> b(std::move(a));
        a.pushBack(20);
        bool ok = (a.size() == 1 && a.front() == 20);
        printTest("Reuse of an object after it has been moved from", ok);
    }

    //18. Lists containing integers
    {
        LinkedList<int> list;
        list.pushBack(100);
        bool ok = (list.front() == 100);
        printTest("Lists containing integers", ok);
    }

    //19. Lists containing strings
    {
        LinkedList<std::string> list;
        list.pushBack("hello");
        bool ok = (list.front() == "hello");
        printTest("Lists containing strings", ok);
    }

    //20. Lists containing a user-defined movable type
    {
        MoveTracker::copyCount = 0;
        MoveTracker::moveCount = 0;

        LinkedList<MoveTracker> list;
        MoveTracker val(5);
        list.pushBack(val);

        bool lvalueCopied = (MoveTracker::copyCount == 1);

        MoveTracker::copyCount = 0;
        MoveTracker::moveCount = 0;

        LinkedList<MoveTracker> list2(std::move(list));

        bool listMovedWithoutElementOps = (MoveTracker::copyCount == 0 
            && MoveTracker::moveCount == 0);

        printTest("Lists containing a user-defined movable type", 
            lvalueCopied && listMovedWithoutElementOps);
    }

    //21. Exception handling for invalid positions
    {
        LinkedList<int> list;
        bool caught1 = false;
        try {
            list.front();
        }
        catch (const std::out_of_range&) {
            caught1 = true;
        }

        bool caught2 = false;
        try {
            list.at(10);
        }
        catch (const std::out_of_range&) {
            caught2 = true;
        }

        printTest("Exception handling for invalid positions", 
            caught1 && caught2);
    }

    //22. Destruction of nonempty lists
    {
        {
            LinkedList<int> list;
            list.pushBack(1);
            list.pushBack(2);
            list.pushBack(3);
        }
        printTest("Destruction of nonempty lists", true);
    }
    return 0;
}
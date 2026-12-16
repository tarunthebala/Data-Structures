/*
* Author: Tarun Balasubramaniam
* Assignment Title: MoveVector
* Assignment Description: MoveVector Driver
* Due Date: 9/13/2026
* Date Created: 9/10/2026
* Date Last Modified: 9/13/2026
*/
#include <iostream>
#include <string>
#include <stdexcept>
#include "MoveVector.h"

struct Tracker {
    static int instances;

    Tracker() { instances++; }
    Tracker(const Tracker&) { instances++; }
    Tracker(Tracker&&) noexcept { instances++; }
    ~Tracker() { instances--; }

    Tracker& operator=(const Tracker& other) {
        return *this;
    }

    Tracker& operator=(Tracker&& other) noexcept {
        return *this;
    }
};

int Tracker::instances = 0;

struct NoDefault {
    int val;
    NoDefault() : val(0) {}
    explicit NoDefault(int v) : val(v) {}
};

void printTest(const std::string& name, bool passed) {
    if (passed) {
        std::cout << "PASS: " << name << "\n";
    }
    else {
        std::cout << "FAIL: " << name << "\n";
    }
}

int main() {

    //1. Default construction
    {
        MoveVector<int> v1;
        bool ok = (v1.size() == 0 && v1.capacity() == 0 && v1.empty());
        printTest("Default construction", ok);
    }

    //2. Construction with zero elements
    {
        MoveVector<int> v2(0);
        bool ok = (v2.size() == 0 && v2.empty());
        printTest("Construction with zero elements", ok);
    }

    //3. Construction with multiple elements
    {
        MoveVector<int> v3(5, 42);
        bool ok = (v3.size() == 5 && v3[0] == 42 && v3[4] == 42);
        printTest("Construction with multiple elements", ok);
    }

    //4. Initializer-list construction
    {
        MoveVector<int> v4{ 10, 20, 30 };
        bool ok = (v4.size() == 3 && v4[0] == 10 &&
            v4[1] == 20 && v4[2] == 30);
        printTest("Initializer-list construction", ok);
    }

    //5. Copying an empty vector
    {
        MoveVector<int> v5_empty;
        MoveVector<int> v5_copy(v5_empty);
        bool ok = v5_copy.empty();
        printTest("Copying an empty vector", ok);
    }

    //6. Copying a nonempty vector
    {
        MoveVector<int> v6{ 1, 2 };
        MoveVector<int> v6_copy(v6);
        v6[0] = 99;
        bool ok = (v6_copy[0] == 1);
        printTest("Copying a nonempty vector", ok);
    }

    //7. Copy assignment over an existing vector
    {
        MoveVector<int> v7_a{ 1 };
        MoveVector<int> v7_b{ 10, 20 };
        v7_b = v7_a;
        bool ok = (v7_b.size() == 1 && v7_b[0] == 1);
        printTest("Copy assignment over an existing vector", ok);
    }

    //8. Self-copy-assignment
    {
        MoveVector<int> v8{ 5, 6 };
        v8 = v8;
        bool ok = (v8.size() == 2 && v8[0] == 5);
        printTest("Self-copy-assignment", ok);
    }

    //9. Move construction
    {
        MoveVector<int> v9_src{ 1, 2 };
        MoveVector<int> v9_dst(std::move(v9_src));
        bool ok = (v9_dst.size() == 2 && v9_src.size() == 0 &&
            v9_src.data() == nullptr);
        printTest("Move construction", ok);
    }

    //10. Move assignment
    {
        MoveVector<int> v10_src{ 1, 2 };
        MoveVector<int> v10_dst{ 3 };
        v10_dst = std::move(v10_src);
        bool ok = (v10_dst.size() == 2 && v10_src.size() == 0 &&
            v10_src.data() == nullptr);
        printTest("Move assignment", ok);
    }

    //11. Self-move-assignment
    {
        MoveVector<int> v11{ 1, 2 };
        v11 = std::move(v11);
        bool ok = (v11.size() == 2);
        printTest("Self-move-assignment", ok);
    }

    //12. Repeated capacity growth
    {
        MoveVector<int> v12;
        for (int i = 0; i < 100; ++i) v12.push_back(i);
        bool ok = (v12.size() == 100 && v12.capacity() >= 100);
        printTest("Repeated capacity growth", ok);
    }

    //13. reserve without growth
    {
        MoveVector<int> v13;
        v13.reserve(10);
        std::size_t cap13 = v13.capacity();
        v13.reserve(5);
        bool ok = (v13.capacity() == cap13);
        printTest("reserve without growth", ok);
    }

    //14. reserve with growth
    {
        MoveVector<int> v14{ 1 };
        v14.reserve(20);
        bool ok = (v14.capacity() >= 20 && v14[0] == 1);
        printTest("reserve with growth", ok);
    }

    //15. shrink_to_fit
    {
        MoveVector<int> v15;
        v15.reserve(50);
        v15.push_back(1);
        v15.shrink_to_fit();
        bool ok = (v15.capacity() == 1 && v15.size() == 1);
        printTest("shrink_to_fit", ok);
    }

    //16. clear
    {
        MoveVector<int> v16{ 1, 2 };
        std::size_t cap16 = v16.capacity();
        v16.clear();
        bool ok = (v16.size() == 0 && v16.capacity() == cap16);
        printTest("clear", ok);
    }

    //17. Reuse after clear
    {
        MoveVector<int> v17{ 1, 2 };
        v17.clear();
        v17.push_back(5);
        bool ok = (v17.size() == 1 && v17[0] == 5);
        printTest("Reuse after clear", ok);
    }

    //18. Reuse of an object after it has been moved from
    {
        MoveVector<int> v18_src{ 1, 2 };
        MoveVector<int> v18_dst(std::move(v18_src));
        v18_src.push_back(10);
        bool ok = (v18_src.size() == 1 && v18_src[0] == 10);
        printTest("Reuse of an object after it has been moved from", ok);
    }

    //19. push_back with an lvalue
    {
        MoveVector<int> v19;
        int x19 = 5;
        v19.push_back(x19);
        bool ok = (v19[0] == 5);
        printTest("push_back with an lvalue", ok);
    }

    //20. push_back with an rvalue
    {
        MoveVector<std::string> v20;
        std::string s20 = "test";
        v20.push_back(std::move(s20));
        bool ok = (v20[0] == "test");
        printTest("push_back with an rvalue", ok);
    }

    //21. emplace_back
    {
        MoveVector<std::pair<int, double>> v21;
        v21.emplace_back(10, 3.14);
        bool ok = (v21[0].first == 10 && v21[0].second == 3.14);
        printTest("emplace_back", ok);
    }

    //22. push_back(vector[0]) when reallocation is required
    {
        MoveVector<int> v22;
        v22.push_back(10);
        v22.push_back(v22[0]);
        bool ok = (v22.size() == 2 && v22[0] == 10 && v22[1] == 10);
        printTest("push_back(vector[0]) when reallocation is required", ok);
    }

    //23. Increasing and decreasing the size with resize
    {
        MoveVector<int> v23{ 1, 2, 3 };
        v23.resize(5);
        bool b1 = (v23.size() == 5);
        v23.resize(2);
        bool b2 = (v23.size() == 2 && v23[0] == 1 && v23[1] == 2);
        printTest("Increasing and decreasing the size with resize", b1 && b2);
    }

    //24. Operation with a move-only type
    {
        MoveVector<std::unique_ptr<int>> v24;
        v24.push_back(std::unique_ptr<int>(new int(99)));
        MoveVector<std::unique_ptr<int>> v24_dst = std::move(v24);
        bool ok = (*v24_dst[0] == 99);
        printTest("Operation with a move-only type", ok);
    }

    //25. Operation with a non-default-constructible type
    {
        MoveVector<NoDefault> v25;
        v25.push_back(NoDefault(77));
        bool ok = (v25[0].val == 77);
        printTest("Operation with a non-default-constructible type", ok);
    }

    //26. Correct destruction of all live objects
    {
        {
            MoveVector<Tracker> v26;
            v26.push_back(Tracker());
            v26.push_back(Tracker());
        }
        bool ok = (Tracker::instances == 0);
        printTest("Correct destruction of all live objects", ok);
    }

    //27. Bounds checking with at
    {
        MoveVector<int> v27{ 10 };
        bool caught27 = false;
        try {
            v27.at(1);
        }
        catch (const std::out_of_range&) {
            caught27 = true;
        }
        bool ok = (v27.at(0) == 10 && caught27);
        printTest("Bounds checking with at", ok);
    }

    //28. Range-based iteration
    {
        MoveVector<int> v28{ 1, 2, 3 };
        int sum28 = 0;
        for (auto val : v28) sum28 += val;
        bool ok = (sum28 == 6);
        printTest("Range-based iteration", ok);
    }
    return 0;
}
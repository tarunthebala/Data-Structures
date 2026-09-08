#include <iostream>
#include <utility>
#include "intArray.h"

using std::cout;
using std::endl;

int testsRun = 0;
int testsPassed = 0;

// ------------------------------------------------------------
// Helper function used by the test driver.
// ------------------------------------------------------------
void check(bool condition, const char* description)
{
    ++testsRun;


    if (condition)
    {
        ++testsPassed;
        cout << "[PASS] " << description << endl;
    }
    else
    {
        cout << "[FAIL] " << description << endl;
    }


}

// ------------------------------------------------------------
// Test 1: Constructor
// ------------------------------------------------------------
void testConstructor()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 1: CONSTRUCTOR" << endl;
    cout << "========================================" << endl;


    intArray a(10);

    check(a.Length() == 10,
        "Constructor correctly stores length");


}

// ------------------------------------------------------------
// Test 2: Zero-length construction
// ------------------------------------------------------------
void testZeroLength()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 2: ZERO-LENGTH OBJECT" << endl;
    cout << "========================================" << endl;


    intArray a(0);

    check(a.Length() == 0,
        "Zero-length object is constructed correctly");


}

// ------------------------------------------------------------
// Test 3: Copy constructor
// ------------------------------------------------------------
void testCopyConstructor()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 3: COPY CONSTRUCTOR" << endl;
    cout << "========================================" << endl;


    intArray original(25);
    intArray copy(original);

    check(original.Length() == 25,
        "Copy constructor leaves source unchanged");

    check(copy.Length() == 25,
        "Copy constructor gives destination correct length");


}

// ------------------------------------------------------------
// Test 4: Copy initialization
// ------------------------------------------------------------
void testCopyInitialization()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 4: COPY INITIALIZATION" << endl;
    cout << "========================================" << endl;


    intArray original(30);

    intArray copy = original;

    check(original.Length() == 30,
        "Copy initialization leaves source unchanged");

    check(copy.Length() == 30,
        "Copy initialization creates correct destination");


}

// ------------------------------------------------------------
// Test 5: Copy assignment
// ------------------------------------------------------------
void testCopyAssignment()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 5: COPY ASSIGNMENT" << endl;
    cout << "========================================" << endl;


    intArray source(40);
    intArray destination(5);

    destination = source;

    check(source.Length() == 40,
        "Copy assignment leaves source unchanged");

    check(destination.Length() == 40,
        "Copy assignment gives destination correct length");


}

// ------------------------------------------------------------
// Test 6: Repeated copy assignment
// ------------------------------------------------------------
void testRepeatedCopyAssignment()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 6: REPEATED COPY ASSIGNMENT" << endl;
    cout << "========================================" << endl;


    intArray a(10);
    intArray b(20);
    intArray c(30);

    a = b;

    check(a.Length() == 20,
        "First copy assignment works");

    a = c;

    check(a.Length() == 30,
        "Second copy assignment releases/replaces old resource");

    check(b.Length() == 20,
        "First source remains unchanged");

    check(c.Length() == 30,
        "Second source remains unchanged");


}

// ------------------------------------------------------------
// Test 7: Self copy assignment
// ------------------------------------------------------------
void testSelfCopyAssignment()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 7: SELF COPY ASSIGNMENT" << endl;
    cout << "========================================" << endl;


    intArray a(50);

    a = a;

    check(a.Length() == 50,
        "Self copy assignment preserves object");


}

// ------------------------------------------------------------
// Test 8: Chained copy assignment
// ------------------------------------------------------------
void testChainedCopyAssignment()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 8: CHAINED COPY ASSIGNMENT" << endl;
    cout << "========================================" << endl;


    intArray a(5);
    intArray b(10);
    intArray c(60);

    a = b = c;

    check(a.Length() == 60,
        "First object receives correct value");

    check(b.Length() == 60,
        "Second object receives correct value");

    check(c.Length() == 60,
        "Source remains unchanged");


}

// ------------------------------------------------------------
// Test 9: Move constructor
// ------------------------------------------------------------
void testMoveConstructor()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 9: MOVE CONSTRUCTOR" << endl;
    cout << "========================================" << endl;


    intArray source(70);

    intArray destination(std::move(source));

    check(destination.Length() == 70,
        "Move constructor transfers length");

    check(source.Length() == 0,
        "Move constructor resets source length");


}

// ------------------------------------------------------------
// Test 10: Move initialization
// ------------------------------------------------------------
void testMoveInitialization()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 10: MOVE INITIALIZATION" << endl;
    cout << "========================================" << endl;


    intArray source(80);

    intArray destination = std::move(source);

    check(destination.Length() == 80,
        "Move initialization transfers resource");

    check(source.Length() == 0,
        "Move initialization leaves source empty");


}

// ------------------------------------------------------------
// Test 11: Move assignment
// ------------------------------------------------------------
void testMoveAssignment()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 11: MOVE ASSIGNMENT" << endl;
    cout << "========================================" << endl;


    intArray source(90);
    intArray destination(15);

    destination = std::move(source);

    check(destination.Length() == 90,
        "Move assignment transfers resource");

    check(source.Length() == 0,
        "Move assignment leaves source empty");


}

// ------------------------------------------------------------
// Test 12: Repeated move assignment
// ------------------------------------------------------------
void testRepeatedMoveAssignment()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 12: REPEATED MOVE ASSIGNMENT" << endl;
    cout << "========================================" << endl;


    intArray destination(1);
    intArray source1(100);
    intArray source2(200);

    destination = std::move(source1);

    check(destination.Length() == 100,
        "First move assignment succeeds");

    check(source1.Length() == 0,
        "First moved-from object becomes empty");

    destination = std::move(source2);

    check(destination.Length() == 200,
        "Second move assignment replaces existing resource");

    check(source2.Length() == 0,
        "Second moved-from object becomes empty");


}

// ------------------------------------------------------------
// Test 13: Self move assignment
// ------------------------------------------------------------
void testSelfMoveAssignment()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 13: SELF MOVE ASSIGNMENT" << endl;
    cout << "========================================" << endl;


    intArray a(110);

    a = std::move(a);

    check(a.Length() == 110,
        "Self move assignment preserves object");


}

// ------------------------------------------------------------
// Test 14: Move from an already moved-from object
// ------------------------------------------------------------
void testMoveFromMovedObject()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 14: MOVING FROM MOVED-FROM OBJECT" << endl;
    cout << "========================================" << endl;


    intArray original(120);

    intArray first(std::move(original));

    check(original.Length() == 0,
        "Original becomes empty after first move");

    check(first.Length() == 120,
        "First destination owns resource");

    intArray second(std::move(original));

    check(second.Length() == 0,
        "Moving an already empty object is safe");

    check(original.Length() == 0,
        "Already moved-from object remains valid");


}

// ------------------------------------------------------------
// Test 15: Copy from moved-from object
// ------------------------------------------------------------
void testCopyFromMovedObject()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 15: COPYING MOVED-FROM OBJECT" << endl;
    cout << "========================================" << endl;


    intArray original(130);
    intArray moved(std::move(original));

    check(original.Length() == 0,
        "Original is empty after move");

    intArray copy(original);

    check(copy.Length() == 0,
        "Copying an empty moved-from object is safe");

    check(moved.Length() == 130,
        "Owner of original resource remains unchanged");


}

// ------------------------------------------------------------
// Test 16: Move assignment from moved-from object
// ------------------------------------------------------------
void testMoveAssignFromMovedObject()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 16: MOVE-ASSIGN EMPTY OBJECT" << endl;
    cout << "========================================" << endl;


    intArray source(140);
    intArray owner(std::move(source));

    intArray destination(25);

    destination = std::move(source);

    check(destination.Length() == 0,
        "Moving empty source produces empty destination");

    check(source.Length() == 0,
        "Empty source remains valid");

    check(owner.Length() == 140,
        "Original resource remains with its owner");


}

// ------------------------------------------------------------
// Test 17: Object lifetime and destructor behavior
// ------------------------------------------------------------
void testScope()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 17: OBJECT LIFETIME" << endl;
    cout << "========================================" << endl;


    {
        intArray a(150);

        check(a.Length() == 150,
            "Object operates correctly inside nested scope");

        cout << "Leaving inner scope..." << endl;
    }

    cout << "If the program continues without crashing," << endl;
    cout << "the destructor successfully handled the resource." << endl;

    check(true,
        "Program survives destruction of local object");


}

// ------------------------------------------------------------
// Test 18: Destruction of moved-from object
// ------------------------------------------------------------
void testMovedObjectDestruction()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST 18: MOVED-FROM DESTRUCTION" << endl;
    cout << "========================================" << endl;


    {
        intArray a(160);
        intArray b(std::move(a));

        check(a.Length() == 0,
            "Moved-from object is empty");

        check(b.Length() == 160,
            "Destination owns transferred resource");

        cout << "Both objects will now be destroyed..." << endl;
    }

    cout << "If no double-delete occurred, this test succeeded."
        << endl;

    check(true,
        "Moved-from and destination objects destroy safely");


}

// ------------------------------------------------------------
// Main
// ------------------------------------------------------------
int main()
{
    cout << "========================================" << endl;
    cout << " intArray Rule of Five Test Driver" << endl;
    cout << "========================================" << endl;


    testConstructor();
    testZeroLength();
    testCopyConstructor();
    testCopyInitialization();
    testCopyAssignment();
    testRepeatedCopyAssignment();
    testSelfCopyAssignment();
    testChainedCopyAssignment();
    testMoveConstructor();
    testMoveInitialization();
    testMoveAssignment();
    testRepeatedMoveAssignment();
    testSelfMoveAssignment();
    testMoveFromMovedObject();
    testCopyFromMovedObject();
    testMoveAssignFromMovedObject();
    testScope();
    testMovedObjectDestruction();

    cout << endl;
    cout << "========================================" << endl;
    cout << "TEST SUMMARY" << endl;
    cout << "========================================" << endl;

    cout << testsPassed << " of "
        << testsRun << " tests passed." << endl;

    if (testsPassed == testsRun)
    {
        cout << endl;
        cout << "ALL FUNCTIONAL TESTS PASSED." << endl;
    }
    else
    {
        cout << endl;
        cout << "ONE OR MORE TESTS FAILED." << endl;
    }

    cout << endl;
    cout << "IMPORTANT:" << endl;
    cout << "Passing these tests does not guarantee that your" << endl;
    cout << "program correctly manages memory. Run the program" << endl;
    cout << "with AddressSanitizer as described in the assignment."
        << endl;

    return 0;


}
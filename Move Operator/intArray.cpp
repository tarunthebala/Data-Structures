/*
AUTHOR: Tarun Balasubramaniam
ASSIGNMENT TITLE:Project 1
ASSIGNMENT DESCRIPTION: Practicing Move Semantics
DUE DATE: 08/30/2026
DATE CREATED: 08/24/2026
DATE LAST MODIFIED: 08/28/2026
*/
#include "intArray.h"
#include <iostream>
#include <algorithm>
using namespace std;

intArray::intArray(size_t len) :length(len), data(new int[length]){
    cout << "Constructor\n";
}

/*
     * description: Destroys the object and releases its dynamically allocated
     * resource.
     * return: none, destructor
     * precondition: the object is in a valid state.
     * postcondition: memory owned by the object has been released.
     */
intArray::~intArray() {
    delete[] data;
    cout << "Destructor\n";
}

/*
 * description: Constructs a deep copy of another intArray object.
 * parameters:
 *   - other: source object to copy.
 * return: none, constructor
 * precondition: other is in a valid state.
 * postcondition: this object contains an independent copy of other's
 * resource and other is unchanged.
 */
intArray::intArray(const intArray& other):length(other.length), data(nullptr) {
    length = other.length;
    if (length > 0){
        data = new int[length];
        copy(other.data, other.data + length, data);
    }

    cout << "In Copy Constructor.\n";

}

/*
 * description: Replaces this object's resource with a deep copy of another
 * intArray object.
 * parameters:
 *   - other: source object to copy.
 * return: reference to this object.
 * precondition: other is in a valid state.
 * postcondition: this object contains an independent copy of other's
 * resource and other is unchanged.
 */
intArray& intArray::operator=(const intArray& other) {
    if (this != &other) {
        delete[] data;
        length = other.length;
        if (length > 0) {
            data = new int[length];
            copy(other.data, other.data + length, data);
        }

        else {
            data = nullptr;
        }
    }
    cout << "Assignment Operator\n";
    return *this;
}

/*
 * description: Retrieves the number of elements in the managed resource.
 * return: size_t containing the current length.
 * precondition: the object is in a valid state.
 * postcondition: the object is unchanged.
 */
size_t intArray::Length() const {
    return length;
}

/*
 * description: Constructs an intArray by transferring ownership of another
 * object's resource.
 * parameters:
 *   - other: source object whose resource will be transferred.
 * return: none, constructor
 * precondition: other is in a valid state.
 * postcondition: this object owns other's former resource; other has length
 * zero and no longer owns the transferred resource.
 */
intArray::intArray(intArray&& other) :length(other.length), data(other.data) {
    other.length = 0;
    other.data = nullptr;
    cout << "Move Copy Constructor.\n";
}

/*
 * description: Replaces this object's resource by transferring ownership
 * from another intArray object.
 * parameters:
 *   - other: source object whose resource will be transferred.
 * return: reference to this object.
 * precondition: other is in a valid state.
 * postcondition: this object owns other's former resource; other has length
 * zero and no longer owns the transferred resource.
 */
intArray& intArray::operator=(intArray&& other) {
    if (this != &other) {
        length = other.length;
        other.length = 0;
        delete[] data;
        data = other.data;
        other.data = nullptr;
    }
    cout << "Move Assignment Operator\n";
    return *this;
    
}

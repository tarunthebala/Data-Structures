/*
 * Author: William A. Booth
 * Assignment Title: Program 1 - Move Operator
 * Assignment Description: Declares the intArray class, which manages a
 * dynamically allocated integer array and demonstrates copy and move semantics.
 * Due Date: N/A
 * Date Created: 08/20/2026
 * Date Last Modified: 08/21/2026
 */

#ifndef INTARRAY_H
#define INTARRAY_H

#include <cstddef>

class intArray
{
private:
    size_t length;   // The length of the resource.
    int* data;       // The dynamically allocated resource.

public:
    /*
     * description: Constructs an intArray with the requested number of elements.
     * parameters:
     *   - len: number of integer elements in the managed array.
     * return: none, constructor
     * precondition: len is a valid size_t value.
     * postcondition: the object owns an integer array of length len.
     */
    explicit intArray(size_t len);

    /*
     * description: Destroys the object and releases its dynamically allocated
     * resource.
     * return: none, destructor
     * precondition: the object is in a valid state.
     * postcondition: memory owned by the object has been released.
     */
    ~intArray();

    /*
     * description: Constructs a deep copy of another intArray object.
     * parameters:
     *   - other: source object to copy.
     * return: none, constructor
     * precondition: other is in a valid state.
     * postcondition: this object contains an independent copy of other's
     * resource and other is unchanged.
     */
    intArray(const intArray& other);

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
    intArray& operator=(const intArray& other);

    /*
     * description: Retrieves the number of elements in the managed resource.
     * return: size_t containing the current length.
     * precondition: the object is in a valid state.
     * postcondition: the object is unchanged.
     */
    size_t Length() const;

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
    intArray(intArray&& other);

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
    intArray& operator=(intArray&& other);
};

#endif

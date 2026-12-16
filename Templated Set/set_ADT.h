/*
 * Author: William A. Booth
 * Assignment Title: Templated Set ADT
 * Course: CSI 3334
 * Assignment Description:
 *     This file defines the abstract interface for a templated set data
 *     structure. A concrete implementation of this interface maintains
 *     a collection of unique objects.
 *
 *     Objects stored in the set are not required to provide built-in
 *     comparison operators. Instead, the concrete implementation uses
 *     a programmer-supplied function pointer to compare objects.
 *
 *     The comparison function must return:
 *
 *         a negative value if lhs < rhs
 *         zero             if lhs == rhs
 *         a positive value if lhs > rhs
 *
 *     Operations that create a new set return a std::unique_ptr to the
 *     abstract set interface. This provides polymorphic behavior while
 *     expressing exclusive ownership of the newly created set.
 *
 *     Concrete implementations must publicly inherit from set_ADT<T>.
 *
 * Due Date: 9/25/2026
 * Date Created: 9/25/2026
 * Date Last Modified: 9/25/2026
 */

#ifndef SET_ADT_H
#define SET_ADT_H

#include <cstddef>
#include <memory>

 /*
  * Author: William A. Booth
  * Assignment Title: Templated Set ADT
  * Course: CSI 3334
  * File: set_ADT.h
  *
  * Description:
  *     Pure abstract interface for a templated Set data structure.
  *
  *     Concrete implementations must publicly inherit from set_ADT<T>
  *     and implement all pure virtual functions.
  *
  *     The comparison function type is provided so derived classes can
  *     compare objects without requiring T to define comparison operators.
  */
template <typename T>
class set_ADT
{
public:
    typedef int (*Compare)(const T& lhs, const T& rhs);

    virtual ~set_ADT() = default;

    virtual bool insert(const T& value) = 0;
    virtual bool erase(const T& value) = 0;
    virtual bool contains(const T& value) const = 0;

    virtual std::size_t size() const = 0;
    virtual bool empty() const = 0;
    virtual void clear() = 0;

    virtual bool equals(const set_ADT<T>& other) const = 0;

    virtual bool isSubsetOf(const set_ADT<T>& other) const = 0;
    virtual bool isProperSubsetOf(const set_ADT<T>& other) const = 0;

    virtual bool isSupersetOf(const set_ADT<T>& other) const = 0;
    virtual bool isProperSupersetOf(const set_ADT<T>& other) const = 0;

    virtual std::unique_ptr<set_ADT<T>>
        setUnion(const set_ADT<T>& other) const = 0;

    virtual std::unique_ptr<set_ADT<T>>
        intersection(const set_ADT<T>& other) const = 0;

    virtual std::unique_ptr<set_ADT<T>>
        difference(const set_ADT<T>& other) const = 0;

    virtual std::unique_ptr<set_ADT<T>>
        symmetricDifference(const set_ADT<T>& other) const = 0;

    virtual bool isDisjoint(const set_ADT<T>& other) const = 0;
};

#endif
#pragma once

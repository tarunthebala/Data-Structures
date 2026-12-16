/*
 * Author: Dr. Booth
 * Assignment Title: Templated Set using a Binary Search Tree
 * Course: CSI 3334
 * Assignment Description:
 *     This program implements a templated set data structure using
 *     public inheritance from the set_ADT abstract base class.
 *
 *     Set elements are stored in a dynamically allocated binary search
 *     tree. Objects stored in the set are not required to implement
 *     built-in comparison operators. Instead, a programmer-supplied
 *     comparison function is used to establish ordering and determine
 *     equality.
 *
 *     The comparison function must return:
 *
 *         a negative value if lhs < rhs
 *         zero             if lhs == rhs
 *         a positive value if lhs > rhs
 *
 *     The set supports insertion, removal, membership testing,
 *     subset and superset relationships, union, intersection,
 *     difference, symmetric difference, and disjointness testing.
 *
 * Due Date: 10/1/2026
 * Date Created: 10/1/2026
 * Date Last Modified: 10/1/2026
 */


#ifndef MYSET_H
#define MYSET_H

#include "set_ADT.h"

#include <cstddef>
#include <memory>

 /*
  * Author: Tarun Balasubramaniam
  * Assignment Title: Templated Set Using a Binary Search Tree
  * Course: CSI 3334
  * File: mySet.h
  *
  * Description:
  *     This file defines the mySet class.
  *
  *     mySet publicly inherits from the pure abstract set_ADT<T>
  *     interface and stores Set elements in a dynamically allocated
  *     Binary Search Tree.
  *
  *     Objects are compared using a programmer-supplied comparison
  *     function.
  *
  *     Students are responsible for implementing all required member
  *     functions.
  */

template <typename T>
class mySet : public set_ADT<T>
{
private:

    /*
     * Node
     *
     * Represents one node in the Binary Search Tree.
     */
    struct Node
    {
        T data;
        Node* left;
        Node* right;

        explicit Node(const T& value)
            : data(value), left(nullptr), right(nullptr)
        {
        }
    };


    /*
     * root
     *
     * Pointer to the root of the Binary Search Tree.
     */
    Node* root;


    /*
     * currentSize
     *
     * Number of values currently stored in the Set.
     */
    std::size_t currentSize;


    /*
     * compare
     *
     * Function pointer used to compare two objects of type T.
     *
     * The comparison function must return:
     *
     *     value < 0   if lhs < rhs
     *     value == 0  if lhs == rhs
     *     value > 0   if lhs > rhs
     */
    typename set_ADT<T>::Compare compare;


    void clearHelper(Node* node)
    {
        if (node != nullptr)
        {
            clearHelper(node->left);
            clearHelper(node->right);
            delete node;
        }
    }


    Node* eraseHelper(Node* node, const T& value,
        bool& removed)
    {
        if (node == nullptr)
        {
            removed = false;
            return nullptr;
        }

        int result = compare(value, node->data);

        if (result < 0)
        {
            node->left = eraseHelper(
                node->left, value, removed);
        }
        else if (result > 0)
        {
            node->right = eraseHelper(
                node->right, value, removed);
        }
        else
        {
            removed = true;
            if (node->left == nullptr)
            {
                Node* temp = node->right;
                delete node;
                currentSize--;
                return temp;
            }
            else if (node->right == nullptr)
            {
                Node* temp = node->left;
                delete node;
                currentSize--;
                return temp;
            }

            Node* successorParent = node;
            Node* successor = node->right;
            while (successor->left != nullptr)
            {
                successorParent = successor;
                successor = successor->left;
            }

            node->data = successor->data;

            if (successorParent != node)
            {
                successorParent->left = eraseHelper(
                    successorParent->left,
                    successor->data, removed);
            }
            else
            {
                node->right = eraseHelper(
                    node->right,
                    successor->data, removed);
            }
        }
        return node;
    }


    void insertAllFrom(const Node* node,
        set_ADT<T>& target) const
    {
        if (node != nullptr)
        {
            target.insert(node->data);
            insertAllFrom(node->left, target);
            insertAllFrom(node->right, target);
        }
    }


    bool containsAll(const Node* node,
        const set_ADT<T>& other) const
    {
        if (node == nullptr)
        {
            return true;
        }
        if (!other.contains(node->data))
        {
            return false;
        }
        return containsAll(node->left, other) &&
            containsAll(node->right, other);
    }


    bool hasIntersection(const Node* node,
        const set_ADT<T>& other) const
    {
        if (node == nullptr)
        {
            return false;
        }
        if (other.contains(node->data))
        {
            return true;
        }
        return hasIntersection(node->left, other) ||
            hasIntersection(node->right, other);
    }


public:

    /*
     * constructor
     *
     * Constructs an empty Set using the supplied comparison
     * function.
     */
    explicit mySet(
        typename set_ADT<T>::Compare compareFunction)
        : root(nullptr), currentSize(0),
        compare(compareFunction)
    {
    }


    /*
     * destructor
     *
     * Releases all dynamically allocated nodes.
     */
    ~mySet() override
    {
        clear();
    }


    /*
     * insert
     *
     * Inserts value into the Set if an equivalent value is not
     * already present.
     *
     * return:
     *     true if value was inserted
     *     false if value was already present
     */
    bool insert(const T& value) override
    {
        if (root == nullptr)
        {
            root = new Node(value);
            currentSize++;
            return true;
        }

        Node* current = root;
        while (true)
        {
            int result = compare(value, current->data);
            if (result < 0)
            {
                if (current->left == nullptr)
                {
                    current->left = new Node(value);
                    currentSize++;
                    return true;
                }
                current = current->left;
            }
            else if (result > 0)
            {
                if (current->right == nullptr)
                {
                    current->right = new Node(value);
                    currentSize++;
                    return true;
                }
                current = current->right;
            }
            else
            {
                return false;
            }
        }
    }


    /*
     * erase
     *
     * Removes value from the Set.
     *
     * return:
     *     true if value was removed
     *     false if value was not present
     */
    bool erase(const T& value) override
    {
        bool removed = false;
        root = eraseHelper(root, value, removed);
        return removed;
    }


    /*
     * contains
     *
     * Determines whether value is contained in the Set.
     */
    bool contains(const T& value) const override
    {
        Node* current = root;
        while (current != nullptr)
        {
            int result = compare(value, current->data);
            if (result < 0)
            {
                current = current->left;
            }
            else if (result > 0)
            {
                current = current->right;
            }
            else
            {
                return true;
            }
        }
        return false;
    }


    /*
     * size
     *
     * Returns the number of values contained in the Set.
     */
    std::size_t size() const override
    {
        return currentSize;
    }


    /*
     * empty
     *
     * Determines whether the Set contains no values.
     */
    bool empty() const override
    {
        return currentSize == 0;
    }


    /*
     * clear
     *
     * Removes all values from the Set.
     */
    void clear() override
    {
        clearHelper(root);
        root = nullptr;
        currentSize = 0;
    }


    /*
     * equals
     *
     * Determines whether this Set and other contain exactly
     * the same values.
     */
    bool equals(
        const set_ADT<T>& other) const override
    {
        if (this->size() != other.size())
        {
            return false;
        }
        return isSubsetOf(other);
    }


    /*
     * isSubsetOf
     *
     * Determines whether every value in this Set is also
     * contained in other.
     */
    bool isSubsetOf(
        const set_ADT<T>& other) const override
    {
        return containsAll(root, other);
    }


    /*
     * isProperSubsetOf
     *
     * Determines whether this Set is a subset of other and
     * the two Sets are not equal.
     */
    bool isProperSubsetOf(
        const set_ADT<T>& other) const override
    {
        return this->size() < other.size() &&
            isSubsetOf(other);
    }


    /*
     * isSupersetOf
     *
     * Determines whether this Set contains every value
     * contained in other.
     */
    bool isSupersetOf(
        const set_ADT<T>& other) const override
    {
        return other.isSubsetOf(*this);
    }


    /*
     * isProperSupersetOf
     *
     * Determines whether this Set is a superset of other and
     * the two Sets are not equal.
     */
    bool isProperSupersetOf(
        const set_ADT<T>& other) const override
    {
        return other.isProperSubsetOf(*this);
    }


    /*
     * setUnion
     *
     * Creates a new Set containing all values appearing in
     * either this Set or other.
     */
    std::unique_ptr<set_ADT<T>>
        setUnion(
            const set_ADT<T>& other) const override
    {
        std::unique_ptr<set_ADT<T>> result(
            new mySet<T>(compare));
        insertAllFrom(root, *result);
        const mySet<T>* otherMySet =
            dynamic_cast<const mySet<T>*>(&other);
        if (otherMySet != nullptr)
        {
            otherMySet->insertAllFrom(
                otherMySet->root, *result);
        }
        return result;
    }


    /*
     * intersection
     *
     * Creates a new Set containing values appearing in both
     * this Set and other.
     */
    std::unique_ptr<set_ADT<T>>
        intersection(
            const set_ADT<T>& other) const override
    {
        std::unique_ptr<set_ADT<T>> result(
            new mySet<T>(compare));
        struct Helper {
            static void populate(
                const Node* node,
                const set_ADT<T>& oth,
                set_ADT<T>& res)
            {
                if (node != nullptr)
                {
                    if (oth.contains(node->data))
                    {
                        res.insert(node->data);
                    }
                    populate(node->left, oth, res);
                    populate(node->right, oth, res);
                }
            }
        };
        Helper::populate(root, other, *result);
        return result;
    }


    /*
     * difference
     *
     * Creates a new Set containing values appearing in this
     * Set but not in other.
     */
    std::unique_ptr<set_ADT<T>>
        difference(
            const set_ADT<T>& other) const override
    {
        std::unique_ptr<set_ADT<T>> result(
            new mySet<T>(compare));
        struct Helper {
            static void populate(
                const Node* node,
                const set_ADT<T>& oth,
                set_ADT<T>& res)
            {
                if (node != nullptr)
                {
                    if (!oth.contains(node->data))
                    {
                        res.insert(node->data);
                    }
                    populate(node->left, oth, res);
                    populate(node->right, oth, res);
                }
            }
        };
        Helper::populate(root, other, *result);
        return result;
    }


    /*
     * symmetricDifference
     *
     * Creates a new Set containing values appearing in
     * exactly one of the two Sets.
     */
    std::unique_ptr<set_ADT<T>>
        symmetricDifference(
            const set_ADT<T>& other) const override
    {
        std::unique_ptr<set_ADT<T>> diff1 =
            this->difference(other);
        std::unique_ptr<set_ADT<T>> diff2 =
            other.difference(*this);

        std::unique_ptr<set_ADT<T>> result(
            new mySet<T>(compare));

        const mySet<T>* d1 =
            dynamic_cast<const mySet<T>*>(
                diff1.get());
        const mySet<T>* d2 =
            dynamic_cast<const mySet<T>*>(
                diff2.get());
        if (d1) d1->insertAllFrom(d1->root, *result);
        if (d2) d2->insertAllFrom(d2->root, *result);

        return result;
    }


    /*
     * isDisjoint
     *
     * Determines whether this Set and other contain no
     * values in common.
     */
    bool isDisjoint(
        const set_ADT<T>& other) const override
    {
        return !hasIntersection(root, other);
    }
};

#endif
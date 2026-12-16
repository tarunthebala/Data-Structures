
#ifndef MOVE_VECTOR_H
#define MOVE_VECTOR_H
/*
* Author: Tarun Balasubramaniam
* Assignment Title: MoveVector
* Assignment Description: Instantiating MoveVector functions
* Due Date: 9/13/2026
* Date Created: 9/10/2026
* Date Last Modified: 9/13/2026
*/

#include <cstddef>
#include <initializer_list>
#include <memory>
#include <stdexcept>
#include <utility>

template <typename T>
class MoveVector {
public:
    using value_type = T;
    using size_type = std::size_t;
    using iterator = T*;
    using const_iterator = const T*;

    //Construction and destruction

    //description: constructs an empty vector with zero size and capacity
    //return: none
    //precondition: none
    //postcondition: m_size and m_capacity are 0, m_data is nullptr
    MoveVector() noexcept {
        m_size = 0;
        m_capacity = 0;
        m_data = nullptr;
    }

    //description: constructs a vector with count initialized elements
    //return: none
    //precondition: count is a valid non-negative integer
    //postcondition: m_size and m_capacity equal count array is allocated
    explicit MoveVector(size_type count) {
        m_size = count;
        m_capacity = count;
        m_data = new value_type[count]();
    }

    //description: constructs a vector filled with count copies of value
    //return: none
    //precondition: value is a valid T object
    //postcondition: m_size and m_capacity equal count, elements equal value
    MoveVector(size_type count, const T& value) {
        m_size = count;
        m_capacity = count;
        m_data = new value_type[count];
        for (size_type i = 0; i < count; i++) {
            m_data[i] = value;
        }
    }

    //description: constructs a vector 
    //initialized with initializer list values
    //return: none
    //precondition: values contains elements of type T
    //postcondition: m_size and m_capacity equal values.size()
    MoveVector(std::initializer_list<T> values) {
        m_size = values.size();
        m_capacity = values.size();
        m_data = new value_type[m_size];
        size_type i = 0;
        for (const auto& val : values) {
            m_data[i++] = val;
        }
    }

    //description: constructs a deep copy of another vector
    //return: none
    //precondition: other is a valid MoveVector instance
    //postcondition: new vector contains exact copies of other's elements
    MoveVector(const MoveVector& other) {
        m_size = other.m_size;
        m_capacity = other.m_capacity;
        m_data = new value_type[m_capacity];
        for (size_type i = 0; i < m_size; i++) {
            m_data[i] = other.m_data[i];
        }
    }

    //description: constructs a vector by moving resources from another vector
    //return: none
    //precondition: other is a valid MoveVector instance
    //postcondition: takes ownership of other's data; other is left empty
    MoveVector(MoveVector&& other) noexcept {
        m_size = other.m_size;
        other.m_size = 0;
        m_capacity = other.m_capacity;
        other.m_capacity = 0;
        m_data = other.m_data;
        other.m_data = nullptr;
    }

    //description: destructs the vector and deallocates dynamic memory
    //return: none
    //precondition: object is in a valid state
    //postcondition: allocated memory for m_data is freed
    ~MoveVector() {
        delete[] m_data;
    }

    //Assignment

    //description: assigns a deep copy of another vector to this vector
    //return: reference to this vector
    //precondition: other is a valid MoveVector instance
    //postcondition: vector contains copies of other's elements
    MoveVector& operator=(const MoveVector& other) {
        if (this != &other) {
            iterator newData = new value_type[other.m_capacity];
            for (size_type i = 0; i < other.m_size; i++) {
                newData[i] = other.m_data[i];
            }
            delete[] m_data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;
            m_data = newData;
        }
        return *this;
    }

    //description: moves internal resources from another vector to this vector
    //return: reference to this vector
    //precondition: other is a valid MoveVector instance
    //postcondition: takes ownership of other's data; other is left empty
    MoveVector& operator=(MoveVector&& other) noexcept {
        if (this != &other) {
            delete[] m_data;
            m_data = other.m_data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;
            other.m_data = nullptr;
            other.m_size = 0;
            other.m_capacity = 0;
        }
        return *this;
    }

    //Element access

    //description: accesses the element at specified 
    //index without bounds check
    //return: reference to the element at index
    //precondition: index < m_size
    //postcondition: returns a reference to m_data[index]
    T& operator[](size_type index) {
        return m_data[index];
    }

    //description: accesses the element at specified 
    //index without bounds check
    //return: const reference to the element at index
    //precondition: index < m_size
    //postcondition: returns a const reference to m_data[index]
    const T& operator[](size_type index) const {
        return m_data[index];
    }

    //description: accesses element at specified index with 
    //bounds checking
    //return: reference to element at index
    //precondition: index < m_size
    //postcondition: returns reference to element or throws 
    //std::out_of_range
    T& at(size_type index) {
        if (index >= m_size) {
            throw std::out_of_range("Index out of range");
        }
        return m_data[index];
    }

    //description: accesses element at specified index with 
    //bounds checking
    //return: const reference to element at index
    //precondition: index < m_size
    //postcondition: returns const reference to element or 
    //throws std::out_of_range
    const T& at(size_type index) const {
        if (index >= m_size) {
            throw std::out_of_range("Index out of range");
        }
        return m_data[index];
    }

    //description: returns reference to the first element
    //return: reference to first element
    //precondition: vector is not empty
    //postcondition: returns reference to m_data[0]
    T& front() { return m_data[0]; }

    //description: returns const reference to the first element
    //return: const reference to first element
    //precondition: vector is not empty
    //postcondition: returns const reference to m_data[0]
    const T& front() const { return m_data[0]; }

    //description: returns reference to the last element
    //return: reference to last element
    //precondition: vector is not empty
    //postcondition: returns reference to m_data[m_size - 1]
    T& back() { return m_data[m_size - 1]; }

    //description: returns const reference to the last element
    //return: const reference to last element
    //precondition: vector is not empty
    //postcondition: returns const reference to m_data[m_size - 1]
    const T& back() const { return m_data[m_size - 1]; }

    //description: returns direct pointer to 
    //underlying memory array
    //return: pointer to internal array
    //precondition: none
    //postcondition: returns pointer m_data
    T* data() noexcept {
        return m_data;
    }

    //description: returns direct const pointer to 
    //underlying memory array
    //return: const pointer to internal array
    //precondition: none
    //postcondition: returns const pointer m_data
    const T* data() const noexcept {
        return m_data;
    }

    //Iterators

    //description: returns iterator pointing 
    //to the first element
    //return: iterator to first element
    //precondition: none
    //postcondition: returns m_data pointer
    iterator begin() noexcept { return m_data; }

    //description: returns const iterator pointing 
    //to the first element
    //return: const iterator to first element
    //precondition: none
    //postcondition: returns const m_data pointer
    const_iterator begin() const noexcept { return m_data; }

    //description: returns iterator pointing past 
    //the last element
    //return: iterator past end of vector
    //precondition: none
    //postcondition: returns m_data + m_size
    iterator end() noexcept { return m_data + m_size; }

    //description: returns const iterator pointing 
    //past the last element
    //return: const iterator past end of vector
    //precondition: none
    //postcondition: returns const m_data + m_size
    const_iterator end() const noexcept { return m_data + m_size; }

    //Capacity

    //description: checks whether the vector is empty
    //return: true if empty, false otherwise
    //precondition: none
    //postcondition: returns boolean result of m_size == 0
    bool empty() const noexcept {
        return m_size == 0;
    }

    //description: returns the number of elements 
    //currently stored
    //return: current size
    //precondition: none
    //postcondition: returns value of m_size
    size_type size() const noexcept {
        return m_size;
    }

    //description: returns the total capacity 
    //of allocated storage
    //return: current capacity
    //precondition: none
    //postcondition: returns value of m_capacity
    size_type capacity() const noexcept {
        return m_capacity;
    }

    //description: expands capacity to at least 
    //newCapacity elements
    //return: none
    //precondition: newCapacity is valid size_type
    //postcondition: m_capacity is updated if 
    //newCapacity > m_capacity
    void reserve(size_type newCapacity) {
        if (m_capacity < newCapacity) {
            iterator newData = new value_type[newCapacity];
            for (size_type i = 0; i < m_size; i++) {
                newData[i] = std::move(m_data[i]);
            }
            delete[] m_data;
            m_data = newData;
            m_capacity = newCapacity;
        }
    }

    //description: reduces capacity to 
    //match the current size
    //return: none
    //precondition: none
    //postcondition: m_capacity equals m_size
    void shrink_to_fit() {
        if (m_capacity != m_size) {
            if (m_size == 0) {
                delete[] m_data;
                m_data = nullptr;
                m_capacity = 0;
            }
            else {
                m_capacity = m_size;
                iterator newData = new value_type[m_capacity];
                for (size_type i = 0; i < m_size; i++) {
                    newData[i] = std::move(m_data[i]);
                }
                delete[] m_data;
                m_data = newData;
            }
        }
    }

    //Modifiers

    //description: clears all elements 
    //from vector without deallocating memory
    //return: none
    //precondition: none
    //postcondition: m_size equals 0
    void clear() noexcept {
        m_size = 0;
    }

    //description: appends a copy of value 
    //to the end of vector
    //return: none
    //precondition: value is a valid T object
    //postcondition: m_size increases by 1, 
    //element added to back
    void push_back(const T& value) {
        T copy = value;
        growCapacity();
        m_data[m_size] = copy;
        m_size++;
    }

    //description: moves a value to the end of the vector
    //return: none
    //precondition: value is an rvalue of type T
    //postcondition: m_size increases by 1, 
    //element moved to back
    void push_back(T&& value) {
        growCapacity();
        m_data[m_size] = std::move(value);
        m_size++;
    }

    //description: constructs an element in-place 
    //at the end of vector
    //return: none
    //precondition: args are valid constructor 
    //arguments for T
    //postcondition: m_size increases by 1, 
    //new element constructed at back
    template <typename... Args>
    void emplace_back(Args&&... args) {
        growCapacity();
        m_data[m_size] = value_type(std::forward<Args>(args)...);
        m_size++;
    }

    //description: removes the last element from vector
    //return: none
    //precondition: vector is not empty
    //postcondition: m_size decreases by 1 if m_size > 0
    void pop_back() {
        if (m_size > 0) {
            m_size--;
        }
    }

    //description: resizes vector to newSize, 
    //default-initializing new elements
    //return: none
    //precondition: newSize is a valid size_type
    //postcondition: m_size equals newSize
    void resize(size_type newSize) {
        if (newSize > m_size) {
            reserve(newSize);
            for (size_type i = m_size; i < newSize; i++) {
                m_data[i] = value_type();
            }
        }
        m_size = newSize;
    }

    //description: resizes vector to newSize, 
    //initializing new elements with value
    //return: none
    //precondition: newSize is valid size_type, 
    //value is a valid T
    //postcondition: m_size equals newSize, 
    //new elements set to value
    void resize(size_type newSize, const T& value) {
        if (newSize > m_size) {
            reserve(newSize);
            for (size_type i = m_size; i < newSize; i++) {
                m_data[i] = value;
            }
        }
        m_size = newSize;
    }

    //description: swaps contents with another 
    //vector instance
    //return: none
    //precondition: other is a valid MoveVector 
    //instance
    //postcondition: contents of this and other 
    //are exchanged
    void swap(MoveVector& other) noexcept {
        iterator temp_data = m_data;
        m_data = other.m_data;
        other.m_data = temp_data;

        size_type temp_size = m_size;
        m_size = other.m_size;
        other.m_size = temp_size;

        size_type temp_capacity = m_capacity;
        m_capacity = other.m_capacity;
        other.m_capacity = temp_capacity;
    }

private:
    size_type m_size;
    size_type m_capacity;
    iterator m_data;

    //description: grows array capacity when 
    //vector reaches current capacity
    //return: none
    //precondition: none
    //postcondition: m_capacity is doubled or 
    //set to 1 if previously 0
    void growCapacity() {
        if (m_size + 1 > m_capacity) {
            size_type newCap = (m_capacity == 0) ? 1 : m_capacity * 2;
            reserve(newCap);
        }
    }
};

#endif
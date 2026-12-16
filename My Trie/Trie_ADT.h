#ifndef TRIE_ADT_H
#define TRIE_ADT_H

#include <cstddef>
#include <string>
#include <vector>

// Trie_ADT
//
// Pure abstract interface for a Trie Abstract Data Type.
//
// A Trie stores a collection of distinct strings and supports efficient
// searching for both complete words and prefixes.
//
// This class defines only the public behavior of a Trie.  It does not
// specify how the Trie is represented internally.  Any concrete class
// derived from Trie_ADT is responsible for implementing the required
// operations and managing its own internal storage.
//
// Unless otherwise specified:
//
//     - Strings are case-sensitive.
//     - Words are assumed to contain lowercase English letters.
//     - Duplicate words are not stored more than once.
//     - The empty string is not considered a valid stored word.
//
// A derived class must implement every pure virtual function declared
// below before objects of that class can be created.
class Trie_ADT
{
public:

    // Virtual destructor.
    //
    // The destructor is virtual so that an object derived from Trie_ADT
    // can be safely destroyed through a Trie_ADT pointer or reference.
    //
    // The "= default" syntax instructs the compiler to generate the
    // standard destructor for this base class.
    //
    // A derived class is responsible for releasing any dynamically
    // allocated resources that it owns.
    virtual ~Trie_ADT() = default;


    // insert
    //
    // Inserts a complete word into the Trie.
    //
    // If the word is not already present, it is added to the Trie.
    // If the word is already stored, the Trie remains unchanged.
    //
    // The empty string is not a valid word and must not be inserted.
    //
    // Parameter:
    //     word
    //         The word to insert.
    //
    // Returns:
    //     true
    //         The word was not previously stored and was successfully
    //         inserted.
    //
    //     false
    //         The word was already stored or is invalid.
    //
    // Postcondition:
    //     If true is returned, contains(word) must return true and the
    //     size of the Trie must increase by one.
    virtual bool insert(const std::string& word) = 0;


    // contains
    //
    // Determines whether a complete word is stored in the Trie.
    //
    // This method tests for a complete stored word, not merely a prefix.
    //
    // For example, if "computer" is stored but "comp" has not been
    // explicitly inserted:
    //
    //     contains("computer")   returns true
    //     contains("comp")       returns false
    //
    // Parameter:
    //     word
    //         The complete word to search for.
    //
    // Returns:
    //     true
    //         The complete word is stored in the Trie.
    //
    //     false
    //         The complete word is not stored in the Trie.
    //
    // This operation must not modify the Trie.
    virtual bool contains(const std::string& word) const = 0;


    // containsPrefix
    //
    // Determines whether at least one stored word begins with the
    // specified prefix.
    //
    // The prefix itself does not have to be a complete stored word.
    //
    // For example, if "computer" is stored:
    //
    //     containsPrefix("comp")       returns true
    //     containsPrefix("computer")   returns true
    //     containsPrefix("xyz")        returns false
    //
    // Parameter:
    //     prefix
    //         The prefix to search for.
    //
    // Returns:
    //     true
    //         At least one stored word begins with the supplied prefix.
    //
    //     false
    //         No stored word begins with the supplied prefix.
    //
    // This operation must not modify the Trie.
    virtual bool containsPrefix(const std::string& prefix) const = 0;


    // remove
    //
    // Removes a complete word from the Trie.
    //
    // If the word is stored, it must be removed without affecting any
    // other stored word that shares some or all of the same prefix.
    //
    // For example, if the Trie contains:
    //
    //     car
    //     card
    //     care
    //
    // removing "car" must leave "card" and "care" unchanged.
    //
    // A concrete implementation should also release any dynamically
    // allocated nodes that are no longer required after the removal.
    //
    // Parameter:
    //     word
    //         The complete word to remove.
    //
    // Returns:
    //     true
    //         The word existed and was successfully removed.
    //
    //     false
    //         The word was not stored in the Trie.
    //
    // Postcondition:
    //     If true is returned, contains(word) must return false and the
    //     size of the Trie must decrease by one.
    virtual bool remove(const std::string& word) = 0;


    // getWordsWithPrefix
    //
    // Returns all complete stored words that begin with the specified
    // prefix.
    //
    // Only complete words are returned.  Prefix paths that do not
    // represent stored words must not appear in the result.
    //
    // The returned words must be in lexicographical order.
    //
    // For example, if the Trie contains:
    //
    //     car
    //     card
    //     care
    //     cat
    //     dog
    //
    // then:
    //
    //     getWordsWithPrefix("car")
    //
    // must return a vector containing:
    //
    //     car
    //     card
    //     care
    //
    // Parameter:
    //     prefix
    //         The prefix used to select words.
    //
    // Returns:
    //     A vector containing all complete stored words beginning with
    //     the supplied prefix, in lexicographical order.
    //
    //     If no stored words begin with the prefix, an empty vector is
    //     returned.
    //
    // This operation must not modify the Trie.
    virtual std::vector<std::string>
        getWordsWithPrefix(const std::string& prefix) const = 0;


    // size
    //
    // Returns the number of complete words currently stored in the Trie.
    //
    // Prefixes that are not themselves complete stored words must not be
    // included in this count.
    //
    // Returns:
    //     The number of complete words stored in the Trie.
    //
    // This operation must not modify the Trie.
    virtual std::size_t size() const = 0;


    // empty
    //
    // Determines whether the Trie currently stores no complete words.
    //
    // Returns:
    //     true
    //         The Trie contains zero stored words.
    //
    //     false
    //         The Trie contains at least one stored word.
    //
    // The following relationship must always hold:
    //
    //     empty() == (size() == 0)
    //
    // This operation must not modify the Trie.
    virtual bool empty() const = 0;


    // clear
    //
    // Removes every stored word from the Trie.
    //
    // A concrete implementation must release all dynamically allocated
    // storage associated with the stored words.
    //
    // After clear() completes:
    //
    //     size()  == 0
    //     empty() == true
    //
    // The Trie object must remain valid and reusable after this operation.
    virtual void clear() = 0;
};
#endif
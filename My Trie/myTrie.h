/*
* Author: Tarun Balasubramaniam
* Assignment Title: MyTrie
* Assignment Description: MyTrie.h
* Due Date: 10/4/2026
* Date Created: 10/1/2026
* Date Last Modified: 10/3/2026
*/
#ifndef MY_TRIE_H
#define MY_TRIE_H

#include "Trie_ADT.h"
#include <string>
#include <vector>
#include <cstddef>
#include <cctype>

class myTrie : public Trie_ADT
{
private:
    static const int ALPHABET_SIZE = 26;

    struct Node {
        Node* children[ALPHABET_SIZE];
        bool endOfWord;

        //description: constructs a trie node with null children
        //return: none
        //precondition: none
        //postcondition: children set to nullptr and isEndOfWord set false
        Node() : endOfWord(false) {
            for (int i = 0; i < ALPHABET_SIZE; ++i) {
                children[i] = nullptr;
            }
        }
    };

    Node* root;
    std::size_t numWords;

    //description: recursively deletes all nodes in a subtree
    //return: none
    //precondition: node is valid pointer or nullptr
    //postcondition: node and its child subtrees are deallocated
    void clearHelper(Node* node);

    //description: recursively assists with removing a word from the trie
    //return: true if current node should be deleted by parent
    //precondition: node is valid pointer or nullptr
    //postcondition: word removed if present and unused nodes freed
    bool removeHelper(Node* node,
        const std::string& word,
        std::size_t depth,
        bool& removed);

    //description: checks if a node has any non-null child pointers
    //return: true if at least one child exists, false otherwise
    //precondition: node is valid pointer or nullptr
    //postcondition: state of trie remains unchanged
    bool hasChildren(const Node* node) const;

    //description: traverses trie to find node for given string
    //return: pointer to end node of string, or nullptr if path absent
    //precondition: str contains valid characters
    //postcondition: state of trie remains unchanged
    const Node* findNode(const std::string& str) const;

    //description: recursively collects all complete words from subtree
    //return: none
    //precondition: node is valid pointer or nullptr
    //postcondition: words added to result in lexicographical order
    void collectWords(const Node* node,
        std::string currentPrefix,
        std::vector<std::string>& result) const;

public:
    //description: constructs an empty myTrie object
    //return: none
    //precondition: none
    //postcondition: root initialized and numWords set to 0
    myTrie();

    //description: destroys myTrie object and releases allocated memory
    //return: none
    //precondition: none
    //postcondition: all dynamically allocated trie nodes are freed
    ~myTrie() override;

    //description: inserts a word into the trie
    //return: true if word added, false if empty or already stored
    //precondition: word contains valid character sequence
    //postcondition: word stored in trie and numWords updated if new
    bool insert(const std::string& word) override;

    //description: checks if word exists as complete stored word
    //return: true if complete word exists in trie, false otherwise
    //precondition: word is valid string
    //postcondition: state of trie remains unchanged
    bool contains(const std::string& word) const override;

    //description: checks if at least one word begins with prefix
    //return: true if prefix exists and trie not empty, false otherwise
    //precondition: prefix is valid string
    //postcondition: state of trie remains unchanged
    bool containsPrefix(const std::string& prefix) const override;

    //description: removes a word from the trie
    //return: true if word found and removed, false otherwise
    //precondition: word is valid string
    //postcondition: word removed, unneeded nodes freed, count updated
    bool remove(const std::string& word) override;

    //description: retrieves all complete words matching given prefix
    //return: vector of complete words in lexicographical order
    //precondition: prefix is valid string
    //postcondition: state of trie remains unchanged
    std::vector<std::string>
        getWordsWithPrefix(const std::string& prefix) const override;

    //description: returns total number of complete stored words
    //return: count of complete words currently stored
    //precondition: none
    //postcondition: state of trie remains unchanged
    std::size_t size() const override;

    //description: checks if trie contains no stored words
    //return: true if trie has zero words, false otherwise
    //precondition: none
    //postcondition: state of trie remains unchanged
    bool empty() const override;

    //description: removes all stored words and frees trie nodes
    //return: none
    //precondition: none
    //postcondition: all non-root nodes deleted, numWords set to 0
    void clear() override;
};

#endif
/*
* Author: Tarun Balasubramaniam
* Assignment Title: MyTrie
* Assignment Description: Instantiating MyTrie.h
* Due Date: 10/4/2026
* Date Created: 10/1/2026
* Date Last Modified: 10/3/2026
*/
#include "myTrie.h"

myTrie::myTrie() : root(new Node()), numWords(0) {}

myTrie::~myTrie() {
    clear();
    delete root;
    root = nullptr;
}

bool myTrie::insert(const std::string& word) {
    bool success = false;

    if (!word.empty()) {
        Node* current = root;
        bool validChar = true;

        for (char ch : word) {
            unsigned char uCh = static_cast<unsigned char>(ch);
            char upperCh = static_cast<char>(std::toupper(uCh));
            int index = upperCh - 'A';

            if (index < 0 || index >= ALPHABET_SIZE) {
                validChar = false;
            }
            else {
                if (current->children[index] == nullptr) {
                    current->children[index] = new Node();
                }
                current = current->children[index];
            }
        }

        if (validChar && !current->endOfWord) {
            current->endOfWord = true;
            ++numWords;
            success = true;
        }
    }

    return success;
}

bool myTrie::contains(const std::string& word) const {
    bool result = false;

    if (!word.empty()) {
        const Node* node = findNode(word);
        if (node != nullptr && node->endOfWord) {
            result = true;
        }
    }

    return result;
}

bool myTrie::containsPrefix(const std::string& prefix) const {
    bool result = false;

    if (!empty()) {
        if (findNode(prefix) != nullptr) {
            result = true;
        }
    }

    return result;
}

bool myTrie::remove(const std::string& word) {
    bool removed = false;

    if (!word.empty()) {
        removeHelper(root, word, 0, removed);
        if (removed) {
            --numWords;
        }
    }

    return removed;
}

std::vector<std::string>
myTrie::getWordsWithPrefix(const std::string& prefix) const {
    std::vector<std::string> result;

    if (!empty()) {
        const Node* prefixNode = findNode(prefix);
        if (prefixNode != nullptr) {
            std::string upperPrefix = "";
            for (char ch : prefix) {
                unsigned char uCh = static_cast<unsigned char>(ch);
                char upperCh = static_cast<char>(std::toupper(uCh));
                upperPrefix.push_back(upperCh);
            }
            collectWords(prefixNode, upperPrefix, result);
        }
    }

    return result;
}

std::size_t myTrie::size() const {
    return numWords;
}

bool myTrie::empty() const {
    return (numWords == 0);
}

void myTrie::clear() {
    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        if (root->children[i] != nullptr) {
            clearHelper(root->children[i]);
            root->children[i] = nullptr;
        }
    }
    numWords = 0;
}

//helper functions

void myTrie::clearHelper(Node* node) {
    if (node != nullptr) {
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            if (node->children[i] != nullptr) {
                clearHelper(node->children[i]);
                node->children[i] = nullptr;
            }
        }
        delete node;
    }
}

const myTrie::Node* myTrie::findNode(const std::string& str) const {
    const Node* result = root;

    for (char ch : str) {
        if (result != nullptr) {
            unsigned char uCh = static_cast<unsigned char>(ch);
            char upperCh = static_cast<char>(std::toupper(uCh));
            int index = upperCh - 'A';

            if (index < 0 || index >= ALPHABET_SIZE ||
                result->children[index] == nullptr) {
                result = nullptr;
            }
            else {
                result = result->children[index];
            }
        }
    }

    return result;
}

bool myTrie::hasChildren(const Node* node) const {
    bool foundChild = false;

    if (node != nullptr) {
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            if (node->children[i] != nullptr) {
                foundChild = true;
            }
        }
    }

    return foundChild;
}

bool myTrie::removeHelper(Node* node,
    const std::string& word,
    std::size_t depth,
    bool& removed) {
    bool shouldDeleteCurrent = false;

    if (node != nullptr) {
        if (depth == word.length()) {
            if (node->endOfWord) {
                node->endOfWord = false;
                removed = true;
                shouldDeleteCurrent = !hasChildren(node);
            }
            else {
                removed = false;
            }
        }
        else {
            unsigned char uCh = static_cast<unsigned char>(word[depth]);
            char upperCh = static_cast<char>(std::toupper(uCh));
            int index = upperCh - 'A';

            if (index >= 0 && index < ALPHABET_SIZE &&
                node->children[index] != nullptr) {
                bool deleteChild = removeHelper(node->children[index],
                    word,
                    depth + 1,
                    removed);

                if (deleteChild) {
                    delete node->children[index];
                    node->children[index] = nullptr;
                    deleteChild = (!node->endOfWord &&
                        !hasChildren(node));
                }
            }
            else {
                removed = false;
            }
        }
    }

    return shouldDeleteCurrent;
}

void myTrie::collectWords(const Node* node,
    std::string currentPrefix,
    std::vector<std::string>& result) const {
    if (node != nullptr) {
        if (node->endOfWord) {
            result.push_back(currentPrefix);
        }

        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            if (node->children[i] != nullptr) {
                char ch = static_cast<char>('A' + i);
                currentPrefix.push_back(ch);
                collectWords(node->children[i], currentPrefix, result);
                currentPrefix.pop_back();
            }
        }
    }
}
/*
* Author: Tarun Balasubramaniam
* Assignment Title: WordFind
* Assignment Description: solve a WordFind from txt
* Due Date: 10/25/2026
* Date Created: 10/19/2026
* Date Last Modified: 10/24/2026
*/
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <cctype>


struct WordOccurrence {
    std::string word;
    int startRow;
    int startColumn;
    int endRow;
    int endColumn;
};

//description: compares two word occurrences so the set keeps them in order.
//             it checks the word first, then start row, start column,
//             end row, and end column.
//return: true if lhs comes before rhs, false otherwise
//precondition: lhs and rhs are filled in
//postcondition: lhs and rhs are not changed
bool operator<(const WordOccurrence& lhs, const WordOccurrence& rhs) {
    if (lhs.word != rhs.word) return lhs.word < rhs.word;
    if (lhs.startRow != rhs.startRow) return lhs.startRow < rhs.startRow;
    if (lhs.startColumn != rhs.startColumn) return lhs.startColumn < rhs.startColumn;
    if (lhs.endRow != rhs.endRow) return lhs.endRow < rhs.endRow;
    return lhs.endColumn < rhs.endColumn;
}

//description: checks if any word in the dictionary starts with the prefix,
//             using lower_bound()
//return: true if some word starts with the prefix, false otherwise
//precondition: the dictionary and the prefix are lowercase
//postcondition: the dictionary is not changed
bool containsPrefix(const std::set<std::string>& dictionary, const std::string& prefix) {
    auto it = dictionary.lower_bound(prefix);
    if (it == dictionary.end()) {
        return false;
    }
    return (it->compare(0, prefix.length(), prefix) == 0);
}

//description: checks if a word reads the same forward and backward
//return: true if the word is a palindrome, false otherwise
//precondition: the word is not empty
//postcondition: the word is not changed
bool isPalindrome(const std::string& word) {
    bool palindrome = true;
    int len = word.length();
    int i = 0;
    while (palindrome && i < len / 2) {
        if (word[i] != word[len - 1 - i]) {
            palindrome = false;
        }
        ++i;
    }
    return palindrome;
}

//description: makes a word occurrence from a word and its start and end cells.
//             if the word is a palindrome, the smaller cell goes first.
//return: the new word occurrence
//precondition: the word was found from (r1, c1) to (r2, c2), counting from 1
//postcondition: a palindrome found both ways gives the same occurrence
WordOccurrence createOccurrence(const std::string& word, int r1, int c1, int r2, int c2) {
    int startR = r1, startC = c1, endR = r2, endC = c2;
    if (isPalindrome(word)) {
        if (r2 < r1 || (r2 == r1 && c2 < c1)) {
            startR = r2;
            startC = c2;
            endR = r1;
            endC = c1;
        }
    }
    return { word, startR, startC, endR, endC };
}

//description: reads the words from the dictionary file, makes them
//             lowercase, and adds them to the set
//return: nothing
//precondition: the file exists and has one word per line
//postcondition: the dictionary has every word once, and maxWordLength
//               is the length of the longest word
void loadDictionary(const std::string& fileName, std::set<std::string>& dictionary,
    size_t& maxWordLength) {
    std::ifstream dictFile(fileName);
    std::string dictWord;
    maxWordLength = 0;
    while (dictFile >> dictWord) {
        for (char& c : dictWord) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        dictionary.insert(dictWord);
        if (dictWord.length() > maxWordLength) {
            maxWordLength = dictWord.length();
        }
    }
}

//description: reads the puzzle size and letters from the puzzle file and
//             makes the letters lowercase
//return: nothing
//precondition: the file exists and starts with the number of rows and
//              columns, followed by the letters
//postcondition: rows and cols hold the puzzle size, and the puzzle holds
//               the lowercase letters
void loadPuzzle(const std::string& fileName, std::vector<std::string>& puzzle,
    int& rows, int& cols) {
    std::ifstream puzzleFile(fileName);
    puzzleFile >> rows >> cols;

    puzzle.assign(rows, "");
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            char ch;
            puzzleFile >> ch;
            puzzle[r].push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
        }
    }
}

//description: starts at every cell and looks in all eight directions,
//             adding one letter at a time and saving any dictionary word found.
//             it stops a direction when the letters are no longer a prefix,
//             it hits the edge, or it reaches the longest word length.
//return: nothing
//precondition: the puzzle and dictionary are loaded and lowercase
//postcondition: results holds every word found in the puzzle
void searchPuzzle(const std::vector<std::string>& puzzle, int rows, int cols,
    const std::set<std::string>& dictionary, size_t maxWordLength,
    std::set<WordOccurrence>& results) {
    const int dr[] = { -1, -1, -1,  0, 0,  1, 1, 1 };
    const int dc[] = { -1,  0,  1, -1, 1, -1, 0, 1 };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            for (int d = 0; d < 8; ++d) {
                std::string candidate = "";
                int currR = r;
                int currC = c;
                bool validPrefix = true;

                while (validPrefix &&
                    currR >= 0 && currR < rows && currC >= 0 && currC < cols &&
                    candidate.length() < maxWordLength) {
                    candidate.push_back(puzzle[currR][currC]);

                    if (dictionary.find(candidate) != dictionary.end()) {
                        results.insert(createOccurrence(candidate, r + 1, c + 1,
                            currR + 1, currC + 1));
                    }

                    validPrefix = containsPrefix(dictionary, candidate);

                    currR += dr[d];
                    currC += dc[d];
                }
            }
        }
    }
}

//description: prints the header and then every word found, in sorted order
//return: nothing
//precondition: results holds the words found by searchPuzzle
//postcondition: everything has been printed, and results is not changed
void printResults(const std::set<WordOccurrence>& results) {
    std::cout << "WORD START_ROW START_COLUMN END_ROW END_COLUMN\n";
    for (const WordOccurrence& occurrence : results) {
        std::cout << occurrence.word << " "
            << occurrence.startRow << " "
            << occurrence.startColumn << " "
            << occurrence.endRow << " "
            << occurrence.endColumn << "\n";
    }
}

int main(int argc, char* argv[]) {
    std::string dictionaryFile = "words.txt";
    std::string puzzleFile = "puzzle.txt";
    if (argc >= 3) {
        dictionaryFile = argv[1];
        puzzleFile = argv[2];
    }

    std::set<std::string> dictionary;
    size_t maxWordLength = 0;
    loadDictionary(dictionaryFile, dictionary, maxWordLength);

    std::vector<std::string> puzzle;
    int rows = 0, cols = 0;
    loadPuzzle(puzzleFile, puzzle, rows, cols);

    std::set<WordOccurrence> results;
    searchPuzzle(puzzle, rows, cols, dictionary, maxWordLength, results);
    printResults(results);

    return 0;
}
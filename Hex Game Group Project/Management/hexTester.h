/*
* Author: Tarun Balasubramaniam
*
* Project Title: Hex Game
* Course: CSI 3334
* Class Description:
*       Runs the game from a script with no window.
*
* Due Date: 12/09/2026
* Date Last Modified: 12/08/2026
*/

#ifndef HEX_TESTER_H
#define HEX_TESTER_H

#include <iosfwd>
#include <iostream>
using namespace std;

class HexTester {
public:
    /*
    * description: Plays each move from input and prints the results.
    * return: bool - false if the board size is bad
    * precondition: Input starts with a board size.
    * postcondition: Results are printed for every move.
    */
    bool run(std::istream& input, std::ostream& output) const;
};

#endif
/*
* Author: Tarun Balasubramaniam
*
* Project Title: Hex Game
* Course: CSI 3334
* Class Description:
*       Function definitions for HexTester.
*
* Due Date: 12/09/2026
* Date Last Modified: 12/08/2026
*/

#include "Management/hexTester.h"
#include "Management/hexGame.h"
#include <iomanip>

using namespace std;

//Play each move and print the results
bool HexTester::run(istream& input, ostream& output) const {
    int size;
    int player, row, col;
    int move = 0;
    bool valid;
    bool p = false;
    //Read board size
    if ((input >> size) && size >= 5 && size <= 19) {

        HexBoard board(size);
        Solver solver;
        HexGame game(board, solver);

        //Read moves
        while (input >> player >> row >> col) {
        
            valid = false;

            //Check for valid coordinates
            if (row >= 0 && col >= 0) {
                valid = game.insertACell(player, row, col);
            }
            //Print move results
            output << "MOVE " << ++move << ": ";

            if (valid) {
                output << "ACCEPTED\n";
            }
            else {
                output << "REJECTED\n";
            }
            //Print current player
            output << "TURN: "
                   << game.getCurrentPlayer() << '\n';

            //Print winner
            output << "WINNER: ";

            if (game.getWinner() == 0) {
                output << "none";
            }
            else {
                output << game.getWinner();
            }

            output << '\n';
            //Print the hash
            output << "HASH: " << uppercase << hex
                   << setfill('0') << setw(8)
                   << game.hashFunction() << dec << '\n';
        }
        p = true;
    }
    return p;
}
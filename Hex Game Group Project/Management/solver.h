/*
 * Author/s: Brodie Lawrence
 *  
 * Description:
 *     Solver class for determining if a player has won the game. Checks recursivly
 *     by starting with all cells on the active players start side, and then calling
 *     recursivly on all neighboring cells, using a temporary set in order to avoid
 *     backtracking.
 */

#ifndef Solver_H
#define Solver_H


#include "Cell/color.h"
#include <set>
#include <cstddef>

//forward declarations
class HexBoard;
class HexCell;

class Solver{
private:


     /* check win recursive helper
     *
     * helper function to check if a player has won,
     * will call neighboring cells of the same color
     * if this is called with a cell at the players win
     * side it will return true
     *
     * return:
     *     true if a player has won
     *     false otherwise
     */
    bool checkWinRecursiveHelper(const HexCell& cell, const HexBoard& board,
            std::set<const HexCell*>& checkedCells, size_t targetDistance,
            int& playerWhoWon) const;    

public:

     /* check win recursive helper
     *
     * function to kick of recursive search for who won the game
     * will call checkWinRecursiveHelper on all rows on players start side
     *
     * return:
     *     true if a player has won
     *     false otherwise
     */
    bool checkWin(const HexBoard& board, EColor color, int& playerWhoWon) const;


};


#endif


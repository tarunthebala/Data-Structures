#include "solver.h"

#include <iostream>
#include "Management/hexBoard.h"


bool Solver::checkWin(const HexBoard& board, EColor color, int& playerWhoWon) const{

    //the amount we traverse in a given direction after each loop
    int xAdd = 0;
    int yAdd = 0;

    switch (color)
    {
        case EColor::RED:
        yAdd = 1;
        break;

       case EColor::BLUE:
        xAdd = 1;
        break;
        
        default:
            std::cerr << "Encountered non red, blue color in win checker" << std::endl;
            break;
    }


    //a struct of cell pointers is used to remember which cells have been visisted
    std::set<const HexCell*> checkedCells;

    /*start the search by attempting to call the recursive
    search on all cells boarding the start side
    */
    int xPos = 0;
    int yPos = 0;
    bool won = false;

    //This will loop over all red starting cells or over all
    //blue starting cells depending on whose turn it was,
    //(determined by color)
    for(size_t i = 0; !won && i < board.getSquareSize(); i++){

        //Look for a cell at that starting location
        const HexCell* cell = board.getCellAtPosition(xPos, yPos);

        //If we find a cell with a matching color at that starting location
        if(cell != nullptr && cell->getColor() == color){
            
            //Check neighboring cells recursively
            won = checkWinRecursiveHelper(*cell, board, checkedCells,
                board.getSquareSize() - 1, playerWhoWon);
        }

        //Go to the next starting cell
        xPos += xAdd;
        yPos += yAdd;
    }

    return won;
}

bool Solver::checkWinRecursiveHelper(const HexCell& cell, const HexBoard& board, 
    std::set<const HexCell*>& checkedCells, size_t targetDistance,
    int& playerWhoWon) const{

    //add self to the list of visited cells to avoid backchecking
    checkedCells.insert(&cell);

    bool won = false;


    //Player 1: RED
    if(cell.getColor() ==  EColor::RED){
        //If their path length is equal to the
        //length of the board, red won
        won = (cell.getX() == targetDistance);
        if (won){
            playerWhoWon = 1;
        }
    }

    //Player 2: BLUE
    else if(cell.getColor() ==  EColor::BLUE){
        //If their path length is equal to the
        //length of the board, blue won
        won = (cell.getY() == targetDistance);
        if (won){
            playerWhoWon = 2;
        }
    }

    //Get the cell neighbors
    std::set<const HexCell*> neighbors = board.getNeighbors(cell);

    //If no win has been discovered, for every neighbor in the set of neighbors:
    for(std::set<const HexCell*>::iterator iterator = neighbors.begin();
        !won && iterator != neighbors.end(); iterator++){
        
        const HexCell* neighborCell = *iterator;
        
        //If the neighbor's color matches the win checker's color
        if(neighborCell->getColor() == cell.getColor()){
            std::set<const HexCell*>::iterator checkIterator = checkedCells.find(neighborCell);
        
            //If that cell has not been visited yet
            if(checkIterator == checkedCells.end()){
                
                //recursive call
                won = checkWinRecursiveHelper(*neighborCell, board, checkedCells, targetDistance,
                playerWhoWon);
            }
        }
    }

    return won;
}

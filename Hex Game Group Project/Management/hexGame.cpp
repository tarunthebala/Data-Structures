/*
* Author: Tarun Balasubramaniam
*
* Project Title: Hex Game
* Course: CSI 3334
* Class Description:
*       Function definitions for HexGame.
*
* Due Date: 12/09/2026
* Date Last Modified: 12/08/2026
*/

#include "hexGame.h"
#include <iostream>
#include <iomanip>
#include <random>
#include "Cell/hexCell.h"

//Parameterized constructor
HexGame::HexGame(HexBoard& board, Solver& solver)
: board(board), solver(solver){
    currentPlayer = 1;
    turn = 1;
    winner = 0;
    obstacleCount = 0;
    draw = false;
}

//Getter function for current player
int HexGame::getCurrentPlayer() const{
    return currentPlayer;
}

//Getter function for turn
int HexGame::getTurn() const{
    return turn;
}

//Getter function for board
const HexBoard& HexGame::getBoard() const{
    return board;
}

//Getter function for solver
const Solver& HexGame::getSolver() const{
    return solver;
}

//Getter function for game status
int HexGame::getGameStatus() const{
    return winner;
}

//Store and read the legal moves
const std::vector<HexMove>& HexGame::getHistory() const{
    return history;
}

//Place a move if it is legal
bool HexGame::insertACell(int turn, size_t x, size_t y){

    //Make sure turn argument matches currentPlayer's turn
    //and there is no winner yet
    bool success = (turn == currentPlayer && winner == 0);

    //If the turn does not match the player
    if (turn != currentPlayer){
      success = false;
    }

        //If there is a winner already, or the game ended in a draw
    if (winner != 0 || draw){
      success = false;
    }

    
    
    //If none of the above are true
    else if (success){
      //board.insert() will check if the cell
      //does not exist and whether it is in
      //proper bounds (see hexBoard.cpp)
      success = board.insert(turn, x, y);

      //Only check for a win if the move was accepted
      if (success){

        //Move the turn counter forward. this-> is needed because
        //the turn parameter hides the turn data member
        this->turn++;
        history.push_back({turn, x, y});
        //Check for a win with the solver
        EColor color = (currentPlayer == 1) ? RED : BLUE;
        solver.checkWin(board, color, winner);

        //Set currentPlayer to 0 if there is a winner
        //and output player that won
        if (winner != 0){
          currentPlayer = 0;
        }

                //If every open cell is filled and nobody won,
        //the game is a draw. This can only happen with obstacles
        else if (board.getCells().size() ==
                 board.getSquareSize() * board.getSquareSize()){
          draw = true;
          currentPlayer = 0;
        }
        //If there is no winner, change player value
        else{
          currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
      }
    }

    return success;
}


//This is a fancy function for printing all the tiles
//in the board
void HexGame::printTiles() const{
    std::cout << std::endl << "TILES: " 
    << std::endl;
    const std::set<HexCell>& cells = board.getCells();
    std::set<std::set<HexCell>> setOfRows;
    std::set<HexCell> rowBuilder;
    std::string emptyCell = "(            )  ";
    size_t currRow = 0;

    //Insert each row into a set of rows
    for (const HexCell& cell : cells){

      //If the next cell's Y is > row,
      //we have finished the row and
      //must insert it into the 
      //setOfRows. Then we set
      //row to point to the new row
      //we are on and reset rowBuilder
      if (cell.getY() > currRow){
        setOfRows.insert(rowBuilder);
        currRow = cell.getY();
        rowBuilder.clear();
      }

      //Otherwise, insert the next cell
      //into the row
      rowBuilder.insert(cell);
    }
    setOfRows.insert(rowBuilder);

    size_t prevRow = 0;
    for (const std::set<HexCell>& row : setOfRows){
      size_t currRow = row.begin()->getY();

      //For every empty row between the current row and
      //the previous row, print a string representing
      //an empty cell
      for (size_t i = prevRow + 1; i < currRow; ++i){
        for (size_t j = 0; j < board.getSquareSize(); ++j){
          std::cout << emptyCell;
        }
        std::cout << std::endl;
      }
    
      //Used for storing x-value of last cell visited
      size_t prevX = 0;
      bool firstCell = true;
      //Print out all cells in that row
      for (const HexCell& cell : row){

        //Output all empty cells in between the last cell
        //and the current cell
        size_t currX = cell.getX();
        for(size_t j = prevX + 1; j < currX; ++j){
          std::cout << emptyCell;
        }

        //We need one more empty cell output if we are on
        //the first cell in the row
        if(firstCell && currX > 0){
          std::cout << emptyCell;
        }

        //Output the cell
        std::cout  << "(" << std::setw(2) << cell.getX() << ", " 
        << std::setw(2) << cell.getY() <<
        ", " << std::setw(7);

        switch (cell.getColor()){
          case RED:
            std::cout << "RED)  ";
            break;
          case BLUE:
            std::cout << "BLUE)  ";
            break;
          case BLOCKED:
            std::cout << "BLOCKED)  ";
            break;
        }

        //Set prevX to contain the x-value
        //of the cell we just visited
        prevX = currX;
        firstCell = false;
      }

      //Output all empty cells that remain in this row
      for (size_t i = prevX + 1; i < board.getSquareSize(); ++i){
        std::cout << emptyCell;
      }
      
      //Print new line and update prevRow
      std::cout << std::endl;
      prevRow = currRow;
    }

    //Output all empty rows that remain after the last row
    for (size_t i = prevRow + 1; i < board.getSquareSize(); ++i){
      for(size_t j = 0; j < board.getSquareSize(); ++j){
        std::cout << emptyCell;
      }
      std::cout << std::endl;
    }

    std::cout << std::endl << "END TILES" << std::endl;
  }

  //Getter function for winner
  int HexGame::getWinner() const{
    return winner;
  }
//************************************************************
// description: calculate a hash value from the board size,  *
//              the color at every board position,           *
//              currentPlayer, and winner                    *
// return: std::size_t                                       *
// pre: board has a valid square size                        *
// post: returns value from 0 to 1000000006; game is not     *
//       changed                                             *
//  Kasiemobi Ojiaku                                         *                 
//************************************************************
std::size_t HexGame::hashFunction() const{
    std::size_t hashVal = 17;
    const std::size_t MOD = 1000000007;
    size_t size = board.getSquareSize();
    size_t row, col;
    int colorValue;
    const HexCell* cell;

    //Include the board size before adding the game information.
    hashVal = (31 * hashVal + size) % MOD;

    //Read every cell in row-major order, including empty cells.
    for (row = 0; row < size; row++){
      for (col = 0; col < size; col++){
        colorValue = 0;
        cell = board.getCellAtPosition(row, col);

                //Use one for red, two for blue and three for an obstacle.
        if (cell != nullptr){
          if (cell->getColor() == RED){
            colorValue = 1;
          }
          else if (cell->getColor() == BLUE){
            colorValue = 2;
          }
          else{
            colorValue = 3;
          }
        }

        //Include the color at this position.
        hashVal = (31 * hashVal + colorValue) % MOD;
      }
    }

    //Include the current player.
    hashVal = (31 * hashVal + currentPlayer) % MOD;

    //Include the game status.
    hashVal = (31 * hashVal + winner) % MOD;

    return hashVal;
}
//restart a new game with an empty board
void HexGame::reset(int size){
    board = HexBoard(size);
    turn = 1;
    winner = 0;
    currentPlayer = 1;
    obstacleCount = 0;
    draw = false;
    history.clear();
}

//Block a random number of cells at random positions
void HexGame::addRandomObstacles(){
    static std::mt19937 generator(std::random_device{}());
    int size = board.getSquareSize();

    std::uniform_int_distribution<int> countPicker(1, size);
    std::uniform_int_distribution<int> positionPicker(0, size - 1);
    int target = countPicker(generator);


    while (obstacleCount < target){
      if (board.insertObstacle(positionPicker(generator),
                               positionPicker(generator))){
        obstacleCount++;
      }
    }
}

//Getter function for obstacle count
int HexGame::getObstacleCount() const{
    return obstacleCount;
}

//Return true if the game is a draw
bool HexGame::isDraw() const{
    return draw;
}
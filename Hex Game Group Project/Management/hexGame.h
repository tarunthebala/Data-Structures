/*
* Author: Tarun Balasubramaniam
*
* Project Title: Hex Game
* Course: CSI 3334
* Class Description:
*       Runs the game rules: moves, turns, wins, and draws.
*
* Due Date: 12/09/2026
* Date Last Modified: 12/08/2026
*/

#ifndef Hex_Game_H
#define Hex_Game_H

#include "Management/hexBoard.h"
#include "Management/solver.h"
#include <vector>

//One legal move
struct HexMove {
    int player;
    size_t row;
    size_t col;
};
//HexGame will have the board, the current turn,
//and whether red will go first
class HexGame{
private:
  HexBoard& board;
  Solver& solver;
  int turn;
  int winner;
  int currentPlayer;
  int obstacleCount;
  bool draw;
  vector<HexMove> history;
public:

  /*
  * description: Parameterized constructor
  * return: N/A                                     
  * precondition: The board and solver have already
  *   been constructed.           
  * postcondition: The game is properly initialized with
  *   the correct starting conditions.
  */
  HexGame(HexBoard& board, Solver& solver);

  /*
  * description: Getter function for current player
  * return: int                                     
  * precondition: The player variable is 1 at turn 1
  *   and has been alternating between 1 and 2 since
  *   the first turn.          
  * postcondition: The game is not modified.
  */
  int getCurrentPlayer() const;

//************************************************************
// description: returns the number of the move about to be   *
//              played                                       *
// return: int                                               *
// pre: game exists; turn starts at 1                        *
// post: returns turn, game is not changed                   *
// Kasiemobi Ojiaku                                          *
//************************************************************
  int getTurn() const;

  /*
  * description: Getter function for board
  * return: const HexBoard&                                     
  * precondition: The board has been properly intialized.           
  * postcondition: The game is not modified.
  */
  const HexBoard& getBoard() const;

  /*
  * description: Getter function for solver
  * return: const Solver&                                     
  * precondition: The solver has been properly intialized.           
  * postcondition: The game is not modified.
  */
  const Solver& getSolver() const;

  /*
  * description: Returns the game status.
  * return: int - 0 or the winner
  * precondition: None.
  * postcondition: The game is not modified.
  */
  int getGameStatus() const;

  //Insertion must be done using the HexGame's
  //insertACell class, which will call the GameBoard's
  //insert function

  /*
  * description: This function is called whenever a cell needs
  *   to be inserted. It will then call board's insert function.
  * return: bool                                    
  * precondition: x, y >= 0 and turn > 0           
  * postcondition: The cell is properly inserted.
  */
  bool insertACell(int turn, size_t x, size_t y);

  /*
  * description: Returns a hash of the game.
  * return: std::size_t
  * precondition: None.
  * postcondition: The game is not modified.
  */
  std::size_t hashFunction() const;

  //This function is to print out all the tiles
  //in a neat format

  /*
  * description: This function is used for testing. All the tiles
  *   are printed in a 2D array format 
  * return: void                           
  * precondition: The board has been properly initialized.        
  * postcondition: The game is not modified
  */
  void printTiles() const;

  /*
  * description: Return the winner (0 if no winner yet) 
  * return: int                           
  * precondition: The value in winner data member properly
  *   indicates who won (0 if no winner yet)
  * postcondition: The game is not modified
  */
  int getWinner() const;

  //Store and read the legal moves
  /*
  * description: Return the vector of that stores
  *   the history of moves completed.
  * return: const std::vector<HexMove>&                           
  * precondition: The vector properly lists the turns
  *   that have been completed.
  * postcondition: The game is not modified
  */
  const std::vector<HexMove>& getHistory() const;

  /*
  * description: Starts a new game.
  * return: void
  * precondition: 5 <= size <= 19
  * postcondition: The board is empty and player 1 goes first.
  */
  void reset(int size);

  /*
  * description: Blocks random cells.
  * return: void
  * precondition: The board is empty.
  * postcondition: Some cells are blocked.
  */
  void addRandomObstacles();

  //Number of blocked cells on the board

  /*
  * description: Return the number of obstacles on the board
  * return: int                        
  * precondition: All obstacles have been properly added.
  * postcondition: The game is not modified
  */
  int getObstacleCount() const;

  //True when every open cell is filled and nobody has won
  /*
  * description: Return whether a draw has occurred.
  * return: bool                        
  * precondition: All cells have been filled in and there
  *   is no winner.
  * postcondition: The game is not modified
  */
  bool isDraw() const;
};

#endif
//Kasiemobi Ojiaku
#ifndef Player_H
#define Player_H


#include "Cell/color.h"
#include <string>

using namespace std;


//Player holds a copy of the three values HexGame uses to keep
//track of the game: the current player, the winner, and the turn.
//Player never changes the game, it only reads these values
class Player{
private:
  int currentPlayer;
  int winner;
  int turn;
public:

//************************************************************
// description: set up a player tracker with the starting    *
//              values of HexGame                            *
// return: none (constructor)                                *
// pre: none                                                 *
// post: currentPlayer is 1, winner is 0, turn is 1          *
// Kasiemobi Ojiaku                                          *
//************************************************************
  Player();

//************************************************************
// description: copy the current player, winner, and turn    *
//              from HexGame                                 *
// return: void                                              *
// pre: values come from HexGame                             *
// post: currentPlayer, winner, and turn match the values    *
//       given                                               *
// Kasiemobi Ojiaku                                          *
//************************************************************
  void update(int currentPlayer, int winner, int turn);

//************************************************************
// description: get the player whose turn it is              *
// return: int                                               *
// pre: none                                                 *
// post: returns 1, 2, or 0 if the game is over; no change   *
//                                                           *
//************************************************************
  int getCurrentPlayer() const;
//************************************************************
// description: get the winner of the game                   *
// return: int                                               *
// pre: none                                                 *
// post: returns 0 if no winner, otherwise 1 or 2; no change *
//                                                           *
//************************************************************
  int getWinner() const;
//************************************************************
// description: get the number of the move about to be played*
// return: int                                               *
// pre: none                                                 *
// post: returns turn; no change                             *
//                                                           *
//************************************************************
  int getTurn() const;

  //Returns the color of the given player,
  //player 1 is red and player 2 is blue
  EColor getColor(int playerNumber) const;

  //Returns how many turns the given player has finished
  int getTurnCount(int playerNumber) const;

  //Returns the direction the given player moves,
  //red goes up the left side, blue goes right along the bottom
  string getDirection(int playerNumber) const;

};


#endif

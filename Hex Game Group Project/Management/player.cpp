//Kasiemobi Ojiaku
#include "player.h"

//Constructor matches the starting values of HexGame
Player::Player(){
    currentPlayer = 1;
    winner = 0;
    turn = 1;
}

//Copy the latest values from HexGame
void Player::update(int currentPlayer, int winner, int turn){
    this->currentPlayer = currentPlayer;
    this->winner = winner;
    this->turn = turn;
}

//Getter functions
int Player::getCurrentPlayer() const{
    return currentPlayer;
}

int Player::getWinner() const{
    return winner;
}

int Player::getTurn() const{
    return turn;
}

//************************************************************
// description: get the color of the given player            *
// return: EColor                                            *
// pre: playerNumber is 1 or 2                               *
// post: returns RED for player 1, otherwise BLUE            *
//                                                           *
//************************************************************
EColor Player::getColor(int playerNumber) const{
    EColor color;

    //Same rule HexGame uses when it checks for a win
    if (playerNumber == 1){
      color = RED;
    }
    else{
      color = BLUE;
    }

    return color;
}

//************************************************************
// description: count the turns the given player has finished*
// return: int                                               *
// pre: playerNumber is 1 or 2; turn starts at 1             *
// post: returns turn / 2 for player 1, (turn - 1) / 2 for   *
//       player 2                                            *
//                                                           *
//************************************************************
int Player::getTurnCount(int playerNumber) const{
    int count;

    //turn is the number of the move about to be played,
    //so turn - 1 moves are finished. Player 1 plays the
    //odd turns and player 2 plays the even turns
    if (playerNumber == 1){
      count = turn / 2;
    }
    else{
      count = (turn - 1) / 2;
    }

    return count;
}

//************************************************************
// description: get the direction the given player moves     *
// return: string                                            *
// pre: playerNumber is 1 or 2                               *
// post: returns UP for red, RIGHT for blue                  *
//                                                           *
//************************************************************
string Player::getDirection(int playerNumber) const{
    string direction;

    //Red goes up the left side, blue goes right along the bottom
   if (getColor(playerNumber) == RED){
            direction = "DOWN";
        }
    else{
            direction = "RIGHT";
        }
    return direction;
}

/* Author(s): Samuel Koehnlein
*
* Project Title: Hex Game
* Course: CSI 3334
* Class Description:
*       Hex Board holds a data member for its size as well as 
*       the set where the game engine stores all the cells.
*       It is also where obstacles are generated and neighboring
*       cells are found.
*
* Due Date: 12/09/2026
* Date Created: 11/01/2026
* Date Last Modified: 12/08/2026
*/

#include "hexBoard.h"
#include "Cell/hexCell.h"
#include <iostream>

HexBoard::HexBoard(size_t squareSize){
    this->squareSize = squareSize;
}

const std::set<HexCell>& HexBoard::getCells() const{
    return boardCells;
}

size_t HexBoard::getSquareSize() const{
    return squareSize;
}

bool HexBoard::insert(int turn, size_t x, size_t y){
    bool insertSuccess = false;

    //We check to see if a cell with these coordinates already exists
    HexCell cellToFind(x, y);
    std::set<HexCell>::iterator foundCell = boardCells.find(cellToFind);

    //If we do not find a cell and the turn argument matches
    //the player member variable
    if (foundCell == boardCells.end()){

      //If the coordinates are within proper bounds
      if (checkBounds(x, y)){

          //Insertion will be a success
          insertSuccess = true;

          //Set color according to turn variable
          EColor color = (turn == 1) ? RED : BLUE;
          cellToFind.setColor(color);

          //Insert cell into board
          boardCells.insert(cellToFind);
      }

      //Cell is out of bounds
      
    }

    //Cell already exists
    
    return insertSuccess;
}

//Place an obstacle on an empty cell. Obstacles are stored in
//boardCells like any other cell, so insert() already rejects
//them and the solver never follows them
bool HexBoard::insertObstacle(size_t x, size_t y){
    bool insertSuccess = false;
    HexCell obstacle(x, y);

    if (checkBounds(x, y) && boardCells.find(obstacle) == boardCells.end()){
        obstacle.setColor(BLOCKED);
        boardCells.insert(obstacle);
        insertSuccess = true;
    }

    return insertSuccess;
}

std::set<const HexCell*> HexBoard::getNeighbors(const HexCell& cell) const {

  //Create a set that will store the neighbors
  //and create a neighbor cell whose coordinates
  //we will change
  std::set<const HexCell*> neighborSet;

  /*there are six posible neighbors for each cell, make an array
  representing the coordinates with 6 elements, 0 is top right,
  and they go around in a circle till we get to top left.
  */
  std::pair<int, int> directions[6];

  //We start by making each element in the array of
  //neighbors have equal coordinates with the given cell
  for(int i = 0; i < 6; i++){
    directions[i].first = cell.getX();
    directions[i].second = cell.getY();
  }

  //Then we apply offsets

  //top right
  directions[0].second -= 1;
  directions[0].first += 1;

  //right
  directions[1].first += 1;

  //bottom right
  directions[2].second += 1;

  //bottom left
  directions[3].first -= 1;
  directions[3].second += 1;

  //left
  directions[4].first -= 1;

  //top left
  directions[5].second -= 1;


  //Add to return array
  for(int i = 0; i < 6; i++){
    const HexCell* neighbor =
    
      //Get the cell at each offset position. This function
      //checks bounds for us.
      getCellAtPosition(directions[i].first, directions[i].second);

      //If we find a cell at the position, insert it into our set
      if(neighbor != nullptr){
        neighborSet.insert(neighbor);
      }
  }

  return neighborSet;
}

bool HexBoard::checkBounds(size_t x, size_t y) const{
    //note, don't need to check negatives because size_t cant be negative
    return ((x < squareSize) && (y < squareSize));
}

const HexCell* HexBoard::getCellAtPosition(size_t x, size_t y) const{

  const HexCell* cell = nullptr;
    
  //If the cell is within the proper bounds
  if(checkBounds(x, y)){
    
    //Find the cell within the set of cells in the board
    HexCell cellToFind(x, y);
    std::set<HexCell>::iterator iterator = boardCells.find(cellToFind);


    //If we do find the cell, set the cell pointer accordingly
    if(iterator != boardCells.end()){
      cell = &*iterator;
    }
  }
  return cell;
}

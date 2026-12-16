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

#ifndef Hex_Board_H
#define Hex_Board_H

#include <set>
#include "Cell/hexCell.h"


//HexBoard will hold the number of cells
//as well as the square dimensions
class HexBoard{
private:
  std::set<HexCell> boardCells;
  size_t squareSize;

public:

  /*
  * description: Constructor     
  * return: N/A                                           
  * precondition: square_size is positive                           
  * postcondition: square_size is properly set and the
  *   boardCells are empty.                  
  *                                                        
  */
  HexBoard(size_t squareSize);

  /*
  * description: Getter function for cells set     
  * return: const std::set<HexCell>&                                           
  * precondition: The set of cells has been initialized.                         
  * postcondition: The board is not modified                                                                
  */
  const std::set<HexCell>& getCells() const;

  /*
  * description: Getter function for size     
  * return: size_t                                          
  * precondition: The size data member has been initialized.                         
  * postcondition: The board is not modified                                                                
  */
  size_t getSquareSize() const;

  /*
  * description: Insert function for putting a cell into
  *   the board     
  * return: bool                                          
  * precondition: HexGame::insertACell() is called first                       
  * postcondition: The inserted cell is rendered by the renderer,
  *   and the insertion is valid.
  */ 
  bool insert(int turn, size_t x, size_t y);

  
  //Place an obstacle on an empty cell. Returns false if the
  //cell is out of bounds or already filled

  /*
  * description: Insert function for putting an obstacle into
  *   the board.     
  * return: bool                                          
  * precondition: The board size is properly initialized.                      
  * postcondition: The cell's insertion is valid and is 
  *     rendered by the renderer.                                                              
  */ 
  bool insertObstacle(size_t x, size_t y);

  
  //Function for getting neighbors, returns a set of cells
  //As of now, all neighbors are returned, even if they
  //are not filled in yet

  /*
  * description: Function for getting all the neighbors of a cell
  * return: std::set<const HexCell*>                                          
  * precondition: The board size is properly initialized
  *   and so is the cell provided as an argument               
  * postcondition: The board is not modified.
  */
  std::set<const HexCell*> getNeighbors(const HexCell& cell) const;

  
  /*
  * description: Returns a pointer to a cell at a given coordinate,
  * and return nullptr if the cell does not exist or the coordinates
  * are out of bounds.
  * return: HexCell*                                     
  * precondition: The set of hex cells properly stores
  *   all hex cells that currently exist.            
  * postcondition: The board is not modified.
  */
  const HexCell* getCellAtPosition(size_t x, size_t y) const;

 
  /*
  * description: Returns whether a set of coordinates 
  *   are inbounds.
  * return: bool                                     
  * precondition: The board has been initialized.           
  * postcondition: The board is not modified.
  */
  bool checkBounds(size_t x, size_t y) const;

};


#endif

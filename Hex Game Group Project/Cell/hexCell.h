/* Author(s): Samuel Koehnlein
*
* Project Title: Hex Game
* Course: CSI 3334
* Class Description:
*       Hex Cell stores a pair of coordinates and a color.
*       There is also a comparison function that first 
*       compares y, then x.
*
* Due Date: 12/09/2026
* Date Created: 11/01/2026
* Date Last Modified: 12/08/2026
*/


#ifndef Hex_Cell_H
#define Hex_Cell_H

#include "color.h"
#include <set>
using namespace std;

class HexCell{
private:
  //Cell has a pair of coordinates and a color
  std::pair<size_t, size_t> coordinates;
  EColor color;
public:

  /*
  * description: Constructor     
  * return: N/A                                           
  * precondition: x and y are positive                            
  * postcondition: Coordinate pair is properly set                    
  *                                                        
  */
  HexCell(size_t x, size_t y){
    coordinates.first = x;
    coordinates.second = y;
  }

  /*
  * description: Getter function for x     
  * return: size_t                                       
  * precondition: coordinates.first is initialized                           
  * postcondition: Cell is not modified                   
  *                                                        
  */
  //Getter functions for coordinates
  size_t getX() const{
    return coordinates.first;
  }


  /*
  * description: Getter function for y    
  * return: size_t                                       
  * precondition: coordinates.second is initialized                           
  * postcondition: Cell is not modified                   
  *                                                        
  */
  size_t getY() const{
    return coordinates.second;
  }


  /*
  * description: Getter function for color    
  * return: EColor                                       
  * precondition: color is initialized                           
  * postcondition: Cell is not modified                   
  *                                                        
  */
  EColor getColor() const{
    return color;
  }
  
  
  /*
  * description: Setter function for x    
  * return: void                                       
  * precondition: x is >= 0                           
  * postcondition: coordinates.first is set to argument value                 
  *                                                        
  */
  void setX(size_t x){
    coordinates.first = x;
  }

  /*
  * description: Setter function for y   
  * return: void                                       
  * precondition: y is >= 0                           
  * postcondition: coordinates.second is set to argument value                 
  *                                                        
  */
  void setY(size_t y){
    coordinates.second = y;
  }

  /*
  * description: Setter function for color   
  * return: void                                       
  * precondition: The selected color is valid                          
  * postcondition: color is set to argument value                 
  *                                                        
  */
  void setColor(EColor color){
    this->color = color;
  }

  /*
  * description: Setter function for coordinates 
  * return: void                                       
  * precondition: x >= and y >= 0                      
  * postcondition: coordinates.first is set to x and
  *   coordinates.second is set to y                
  *                                                        
  */
  void setCoordinates(size_t x, size_t y){
    coordinates.first = x;
    coordinates.second = y;
  }

  /*
  * description: Less-than-operator  
  * return: bool                                       
  * precondition: The coordinates of both cells are
  *   properly set.              
  * postcondition: The cell is not modified              
  *                                                        
  */
  bool operator<(const HexCell& rhs) const;
};

#endif
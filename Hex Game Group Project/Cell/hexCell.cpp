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

#include "hexCell.h"

//This is needed for searching for existing cells. 
bool HexCell::operator<(const HexCell& rhs) const{
    bool returnFlag;

    //Compare by y, unless they are equal, in which case compare by x.
    if(coordinates.second == rhs.coordinates.second){
        returnFlag = (coordinates.first < rhs.coordinates.first);
    }
    else{
      returnFlag = (coordinates.second < rhs.coordinates.second);
    }

    return returnFlag;
  }
/*
* Author: Nahum Eyasu
*
* Project Title: Hex Game
* Course: CSI 3334
* Assignment Description:
*     StartMenu class to draw the shapes/text
      necessary for the games start menu.
*
* Due Date: 12/09/2026
* Date Created: 11/30/2026
* Date Last Modified: 12/7/2026
*/

#ifndef START_MENU_H
#define START_MENU_H

#include "Plotter/SDL_Plotter.h"
#include "Plotter/letters.h"

using namespace std;

class StartMenu {
public:
    //create/draw a filled rectangle

   /*
    * description: made to draw a filled in rectangle using sdl_plotter
    * return: void
    * precondition: Rectangle coordinates are within the window
    * postcondition: The rectangle is drawn in with the given color
    */
    void drawARectangle(SDL_Plotter& plotter, int leftEdge, int topEdge,
                 int rightEdge, int bottomEdge, int r, int g, int b);


    //make the start screen and play button
   /*
    * description: made to draw the start menu and it's board size buttons
    * return: void
    * precondition: chosenSize is 7, 9, or 11
    * postcondition: The menu is drawn with the chosen size highlighted
    */
    void draw(SDL_Plotter& plotter, int chosenSize);

    //return selected board size, or 0 if no button was clicked
    /*
    * description: made to check which board size button was clicked
    * return: integer (7, 9, 11, or 0)
    * precondition: click contains mouse coordinates
    * postcondition: returns the selected size or 0 if none was clicked
    */
    int clickedSize(point click) const;

    //make sure the play button was clicked properly
    /*
    * description: made to check if the play button was clicked on or not
    * return: bool
    * precondition: click contains mouse coordinates
    * postcondition: returns true if inside the Play button, false otherwise
    */
    bool clickedPlay(point click) const;
};

#endif

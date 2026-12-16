/*
* Author: Nahum Eyasu
*
* Project Title: Hex Game
* Course: CSI 3334
* Assignment Description:
*       Letters Class with a function to implement a basic
        alphabet/numbers/symbols by interpreting characters
        as a 7 * 5 grid to plot points into that letter and
        a function to draw entire words by repeatedly calling the other function.
*
* Due Date: 12/09/2026
* Date Created: 11/30/2026
* Date Last Modified: 12/7/2026
*/

#ifndef LETTERS_H
#define LETTERS_H

#include "Plotter/SDL_Plotter.h"
#include <string>

using namespace std;

//simple letters that can be used anywhere in the game
class Letters {
public:
    //draw one letter using a 5 by 7 pixel pattern
    /*
    * description: Draws one character using a 5 by 7 pixel grid.
    * return: void
    * precondition: size > 0 and RGB values are from 0 to 255.
    * postcondition: The character is drawn at the given coordinates.
    */
    void drawLetter(SDL_Plotter& plotter, char letter,
                    int xCord, int yCord, int size, int r, int g, int b);

    //Draw a word or sentence
   
    /*
    * description: Draws a word or sentence one letter at a time.
    * return: void
    * precondition: size > 0 and RGB values are from 0 to 255.
    * postcondition: The supported characters are drawn with spacing.
    */
    void drawText(SDL_Plotter& plotter, string text,
                  int xCord, int yCord, int size, int r, int g, int b);
};

#endif

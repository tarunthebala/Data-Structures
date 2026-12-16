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

#include "Plotter/StartMenu.h"

using namespace std;

void StartMenu::drawARectangle(SDL_Plotter& plotter, int leftEdge, int topEdge,
                        int rightEdge, int bottomEdge, int r, int g, int b) {
    //pixel coordinates
    int xCord;
    int yCord;

    //Fill the rectangle with pixels, one row at a time
    for (yCord = topEdge; yCord < bottomEdge; yCord++) {
        for (xCord = leftEdge; xCord < rightEdge; xCord++) {
            plotter.plotPixel(xCord, yCord, r, g, b);
        }
    }
}

void StartMenu::draw(SDL_Plotter& plotter, int chosenSize) {
    Letters letters;
    int borderfor7 = 24;
    int borderfor9 = 24;
    int borderfor11 = 24;

    //Highlight the currently selected board size
    if (chosenSize == 7) {
        borderfor7 = 245;
    }
    else if (chosenSize == 9) {
        borderfor9 = 245;
    }
    else {
        borderfor11 = 245;
    }

    //Draw the title and instructions
    plotter.clear();
    drawARectangle(plotter, 0, 0, 800, 285, 0, 100, 0);

    letters.drawText(plotter, "HEX GAME", 256, 155,
                     6, 255, 215, 0);

    letters.drawText(plotter, "CASHION CODERS", 274, 230,
                     3, 255, 215, 0);

    letters.drawText(plotter, "CHOOSE SIZE", 334, 293,
                     2, 0, 100, 0);

    //Draw board size buttons
   drawARectangle(plotter, 100, 315, 270, 385,
            borderfor7, 100, 0);
    drawARectangle(plotter, 108, 323, 262, 377, 255, 215,0 );
    letters.drawText(plotter, "7X7", 149, 336, 4,
                     0, 100, 0);

    drawARectangle(plotter, 315, 315, 485, 385,
            borderfor9, 100, 0);
    drawARectangle(plotter, 323, 323, 477, 377, 255, 215, 0);
    letters.drawText(plotter, "9X9", 364, 336, 4,
                     0, 100, 0);

    drawARectangle(plotter, 530, 315, 700, 385,
            borderfor11, 100, 0);
    drawARectangle(plotter, 538, 323, 692, 377, 255, 215, 0);
    letters.drawText(plotter, "11X11", 570, 339, 3,
                     0, 100, 0);

    //Draw Play button
    drawARectangle(plotter, 265, 430, 535, 530, 0, 100, 0);
   drawARectangle(plotter, 272, 437, 528, 523, 255, 215, 0);
    letters.drawText(plotter, "PLAY", 340, 457, 5,
                     0, 100, 0);
}

int StartMenu::clickedSize(point click) const {
    int size = 0;

    //Check which board size button contains the click
    if (click.y >= 315 && click.y <= 385) {
        if (click.x >= 100 && click.x <= 270) {
            size = 7;
        }
        else if (click.x >= 315 && click.x <= 485) {
            size = 9;
        }
        else if (click.x >= 530 && click.x <= 700) {
            size = 11;
        }
    }

    return size;
}

bool StartMenu::clickedPlay(point click) const {
    //Check if the click is inside the Play button
 bool r = false;
    if(click.x >= 265 && click.x <= 535 &&
           click.y >= 430 && click.y <= 530){
       r = true;
    }
return r;
}
  

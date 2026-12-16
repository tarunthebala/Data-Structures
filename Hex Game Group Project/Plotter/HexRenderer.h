/*
* Author(s): Samuel Koehnlein, Brodie Lawrence
*
* Project Title: Hex Game
* Course: CSI 3334
* Class Description:
*       Hex Renderer has methods that draw the board
*       as well as methods for drawing the arrows
*       that indicate the direction each player moves
*       along. Data members include the board size,
*       the starting coordinates of the board,
*       and the sizes of the lines that are used to draw
*       the hexes (radius and thickness)
*
* Due Date: 12/09/2026
* Date Created: 12/02/2026
* Date Last Modified: 12/08/2026
*/

#ifndef HEX_RENDERER_H
#define HEX_RENDERER_H

#include "Plotter/SDL_Plotter.h"

#include <iomanip>
#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>
#include "Management/hexBoard.h"

using namespace std;

//Hex Renderer class
class HexRenderer{

private:
    int boardSize;

    //radius is how long the sides are
    int radius;

    //thickness is how thick the sides are
    int thickness;

    //These starting coordinates are for where
    //the top-left corner of the board is
    int startX;
    int startY;

    HexBoard* hexBoard;

    
    
    //Used in drawVerticalLine()
    static const double PI;
    
    /** Height of the demonstration window in pixels. */
    static const int WINDOW_ROWS;

    /** Width of the demonstration window in pixels. */
    static const int WINDOW_COLS;

    /*
    * description: converts a position in the game (indexes starting at zero)
    * to a position in screen space
    * return: void                        
    * precondition: game cords should be inbounds or result will
    * be outside bounds of board
    * postcondition: renderXCord and renderYCord will be set to screen Positions
    */
    void gameToSreenPos(int gameXCord, int gameYCord, int& renderXCord, int& renderYCord);

    //Draws a straight line that is thick pixels wide
    void drawThickLine(int x1, int y1, int x2, int y2,
        int thick, int r, int g, int b);

    //Draws a thick line with an arrowhead at (x2, y2)
    void drawArrow(int x1, int y1, int x2, int y2,
        int thick, int r, int g, int b);

    /*
    * description: Draw a line at an angle. This is for drawing the
    *   hexagon outline.
    * return: void                        
    * precondition: 0 <= x < WINDOW_COLS, 0 <= y < WINDOW_ROWS,
    *   0 <= r, g, b <= 255, length < WINDOW_COLS, angle != 90
    * postcondition: The line properly renders at the given angle.
    */
    void drawVerticalLine(int x, int y, int r, int g, int b,
        int length, int angle);

    /*
    * description: This draws a triangle that is used to help 
    *   fill in a hexagon
    * return: void                        
    * precondition: 0 <= x < WINDOW_COLS, 0 <= startY < endY < WINDOW_ROWS,
    *   0 <= r, g, b <= 255
    * postcondition: The triangle properly renders inside the outline.
    */
    void drawHexTriangle(int x, int startY, int endY, bool flipped, 
        int r, int g, int b);

    /*
    * description: This draws a rectangle that is used to help 
    *   fill in a hexagon
    * return: void                        
    * precondition: 0 <= x < WINDOW_COLS, 0 <= startY < endY < WINDOW_ROWS,
    *   0 <= r, g, b <= 255
    * postcondition: The square properly renders inside the outline.
    */
    void drawHexSquare(int x, int y, int r, int g, int b);


public:

    //Plotter pointer for plotting each point
    SDL_Plotter* plotter;

    void drawPlacedTiles();

    //Draws the red arrow up the left side and the blue arrow
    //along the bottom. The arrow of the player whose turn
    //it is gets drawn thicker
    void drawDirectionArrows(int currentPlayer);

    /*
    * description: converts a screen position to a game position
    * the math for this is just the inverse of game to screen
    * return: bool, whether the game position is in bounds                        
    * precondition: nonee
    * postcondition: int and yIndex will be set to game Positions
    */
    bool renderToGamePos(point clickPoint, int& xIndex, int& yIndex);
     
    /*
    * description: Default constructor that is needed since the board has
    *   a renderer member.
    * return: N/A                        
    * precondition: This is only used for the board's construction.
    * postcondition: Everything is value-initalized to default values.
    */
    HexRenderer(){
        boardSize = 0;
        plotter = nullptr;
        startX = 0;
        startY = 0;
        radius = 0;
        thickness = 0;
    }

    //Use this constructor when actually making the renderer
    /*
    * description: This is the constructor that is actually used
    *   for building the renderer.
    * return: N/A                        
    * precondition: This is the only one actually used for defining
    *   a HexRenderer object.
    * postcondition: The plotter initializes successfully and the
    *   parameters for drawing the board will cause it to fit within
    *   the screen.
    */
    HexRenderer(int boardSize, int thickness, HexBoard* board) : boardSize(boardSize), 
        thickness(thickness), hexBoard(board) {
        
        //Create a new plotter and set the bounds for the board
        //according to the dimensions of the window
        plotter = new SDL_Plotter(WINDOW_ROWS, WINDOW_COLS, true);
        startX = 0.1 * WINDOW_COLS;
        int endX = 0.9 * WINDOW_COLS;
        startY = 0.1 * WINDOW_ROWS;
        int endY = 0.9 * WINDOW_ROWS;

        //The sizes of the hexagons are set according to the
        //board size and the size of the window.
        radius = min( (endX - startX) / sqrt(3), (endY - startY) / 2.0);
        radius = radius / (boardSize);
    };

    //Since we have a dynamically allocated plotter, we must
    //deallocate it

    /*
    * description: Destructor
    * return: N/A                        
    * precondition: A plotter has been dynamically allocated.
    * postcondition: The memory that the plotter is using is
    *   freed.
    */
    ~HexRenderer(){
        delete plotter;
    }

    /*
    * description: Getter function for the board size
    * return: int                        
    * precondition: The board size matches the Board's board size.
    * postcondition: The correct board size is returned.
    */
    int getBoardSize(){
      return boardSize;
    }
    
    //Adjust the hexagon size to fit a different board
    
    /*
    * description: Setter function for the board size
    * return: void                        
    * precondition: The size argument is not negative.
    * postcondition: The board size matches the Board's board size.
    */
    void setBoardSize(int size);

    //Draw the outline of the hexagon by drawing six lines 
    //at different angles
    /*
    * description: Draws the outline of a hexagon
    * return: void                        
    * precondition: 0 <= x <= WINDOW_COLS, 0 <= y <= WINDOW_ROWS,
    *   0 <= r, g, b <= 255
    * postcondition: The result is properly shaped like a hexagonal outline
    */
    void drawHexagonalOutline(int x, int y, int r, int g, int b);

    /*
    * description: This will draw the board by drawing a bunch of hexagonal
    *   outlines.
    * return: void                        
    * precondition: The board size has been properly initialized.
    * postcondition: The result is a properly drawn HexBoard.
    */
    void drawHexBoard();

    
    /*
    * description: This will draw a filled-in hexagon without the outline.
    * return: void                        
    * precondition: 0 <= x <= WINDOW_COLS, 0 <= y <= WINDOW_ROWS,
    *   0 <= r, g, b <= 255. This is only called in a hexagon that already
    *   has an outline.
    * postcondition: The hexagon is properly filled in. Note: Sometimes,
    *   due to rounding, there is one tiny section of it that is one pixel
    *   wide that is not filled in.
    */
    void drawHexagon(int x, int y, int r, int g, int b);
};

#endif

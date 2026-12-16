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

#include "HexRenderer.h"

//Here is where you can modify the window size
const double HexRenderer::PI = 3.141593;
const int HexRenderer::WINDOW_COLS = 800;
const int HexRenderer::WINDOW_ROWS = 600;

void HexRenderer::drawPlacedTiles(){

    const std::set<HexCell>& cells =  hexBoard->getCells();

    //loop through all placed cells
    for(const HexCell& cell : cells){
        int renderX = 0;
        int renderY = 0;
        gameToSreenPos(cell.getX(), cell.getY(), renderX, renderY);

        int r = 0;
        int g = 0;
        int b = 0;
        if(cell.getColor() == EColor::RED){
            r = 255;
        }
        else if(cell.getColor() == EColor::BLUE){
            b = 255;
        }
        else if(cell.getColor() == EColor::BLOCKED){
            r = 128;
            g = 128;
            b = 128;
        }

        drawHexagon(renderX, renderY, r, g, b);
    }
}

void HexRenderer::gameToSreenPos(int gameXCord, int gameYCord, int& renderXCord, int& renderYCord){

    renderXCord = startX + (sqrt(3) * radius * gameYCord)
              + (sqrt(3) / 2 * radius * gameXCord);
    renderYCord = startY + (1.5 * radius * gameXCord);
}

//inversion of the formula to calculate cell screen position from game index,
//this calculates game index from screen position
bool HexRenderer::renderToGamePos(point clickPoint, int& xIndex, int& yIndex){

    //todo: this math works but seems to have inconsistent results
    //on the edge of hexagons, this should be improved before
    //final submission
   float gameX = (clickPoint.y - startY) / (1.5f * radius);
   float gameY = (clickPoint.x - startX -
    (sqrt(3) / 2 * radius * gameX)) / (sqrt(3) * radius);

   xIndex = round(gameX);
   yIndex = round(gameY);
    //return whether the clicked point is on the game board
    return (xIndex >= 0 && xIndex < boardSize
        && yIndex >= 0 && yIndex < boardSize);
}

//************************************************************
// description: draw a straight line that is thick pixels    *
//              wide                                         *
// return: void                                              *
// pre: thick is at least 1; plotter exists                  *
// post: line is drawn; nothing is drawn if length is 0      *
//                                                           *
//************************************************************
void HexRenderer::drawThickLine(int x1, int y1, int x2, int y2,
    int thick, int r, int g, int b){

    //Work out how long the line is
    double dx = x2 - x1;
    double dy = y2 - y1;
    double length = sqrt(dx * dx + dy * dy);

    //A line with no length has nothing to draw
    if (length > 0){

        //Walk along the line one pixel at a time
        for (int step = 0; step <= length; step++){
            int x = x1 + dx * step / length;
            int y = y1 + dy * step / length;

            //Plot a small square at each step to make it thick
            for (int tx = 0; tx < thick; tx++){
                for (int ty = 0; ty < thick; ty++){
                    (*plotter).plotPixel(x + tx - thick / 2,
                        y + ty - thick / 2, r, g, b);
                }
            }
        }
    }
}

void HexRenderer::drawHexSquare(int x, int y, int r, int g, int b){
    for (int i = x - (sqrt(3) / 2 * radius) + thickness; i <= x + (sqrt(3) / 2 * radius); ++i){
        for (int j = y - (0.5 * radius); j <= y + (0.5 * radius); ++j){
            (*plotter).plotPixel(i, j, r, g, b);
        }
    }
}

//************************************************************
// description: draw a thick line with an arrowhead at the   *
//              end point                                    *
// return: void                                              *
// pre: thick is at least 1; plotter exists                  *
// post: arrow is drawn pointing from start to end           *
//                                                           *
//************************************************************
void HexRenderer::drawArrow(int x1, int y1, int x2, int y2,
    int thick, int r, int g, int b){

    //Draw the shaft of the arrow
    drawThickLine(x1, y1, x2, y2, thick, r, g, b);

    //The angle the arrow points and how long the head is
    double angle = atan2(y2 - y1, x2 - x1);
    double headLength = 10 + 2 * thick;

    //Draw two short lines that sweep back from the tip,
    //one on each side of the shaft
    for (int side = -1; side <= 1; side += 2){
        double headAngle = angle + side * 150 * (PI / 180);
        int headX = x2 + headLength * cos(headAngle);
        int headY = y2 + headLength * sin(headAngle);

        drawThickLine(x2, y2, headX, headY, thick, r, g, b);
    }
}

void HexRenderer::setBoardSize(int size){
    boardSize = size;
    
    int endX = 0.9 * WINDOW_COLS;
    int endY = 0.9 * WINDOW_ROWS;

    radius = min((endX - startX) / sqrt(3),
        (endY - startY) / 2.0) / boardSize;
}

void HexRenderer::drawHexagonalOutline(int x, int y, int r, int g, int b){
    //The left side
    drawVerticalLine(x - (sqrt(3) / 2 * radius), y - (0.5 * radius), r, g, b, radius, 0);

    //The right side
    drawVerticalLine(x + (sqrt(3) / 2 * radius), y - (0.5 * radius), r, g, b, radius, 0);

    //The bottom sides
    drawVerticalLine(x, y + radius, r, g, b, radius, -120);
    drawVerticalLine(x, y + radius, r, g, b, radius, 120);

    //The top sides
    drawVerticalLine(x, y - radius, r, g, b, radius, -60);
    drawVerticalLine(x, y - radius, r, g, b, radius, 60);
}

void HexRenderer::drawHexBoard(){
    //Each row
    for (int i = 0; i < boardSize; ++i){
        //For each cell in the row
        for (int j = 0; j < boardSize; ++j){

            //Set the x and y coordinates of the hexagon's center
            //and create a pair out of it
            int x = startX + (sqrt(3) * radius * j)
                + (sqrt(3) / 2 * radius * i);
            int y = startY + (1.5 * radius * i);

            //Push it into our row vector and draw outline
            drawHexagonalOutline(x, y, 0, 0, 0);
        }
    }
}

//Drawing a filled-in hexagon involves drawing two triangles and a square
void HexRenderer::drawHexagon(int x, int y, int r, int g, int b){
    drawHexTriangle(x, y - radius, y - (0.5 * radius), false, r, g, b);
    drawHexTriangle(x, y + radius, y + (0.5 * radius), true, r, g, b);
    drawHexSquare(x, y, r, g, b);
}

//************************************************************
// description: draw the red arrow up the left side and the  *
//              blue arrow along the bottom of the board     *
// return: void                                              *
// pre: board is drawn; boardSize is at least 2              *
// post: active player's arrow is thick, other is thin; both *
//       thin if currentPlayer is 0                          *
//                                                           *
//************************************************************
void HexRenderer::drawDirectionArrows(int currentPlayer){

    //The space between the hexagons and the arrows, and the
    //last index of the board
    int gap = 12;
    int last = boardSize - 1;

    //Half the width of one hexagon
    double halfWidth = (sqrt(3) / 2) * radius;

    //The arrow of the player whose turn it is is thicker
    int redThick = (currentPlayer == 1) ? 5 : 2;
    int blueThick = (currentPlayer == 2) ? 5 : 2;

    //Left arrow: starts beside the bottom-left hexagon and
    //points up to the top-left hexagon, parallel to the
    //slanted left side of the board
    int leftStartX = startX + halfWidth * last - halfWidth - gap;
    int leftStartY = startY + 1.5 * radius * last;
    int leftEndX = startX - halfWidth - gap;
    int leftEndY = startY;

    //Bottom arrow: starts under the left end of the bottom
    //row and points right to the other end
    int bottomY = startY + 1.5 * radius * last + radius + gap;
    int bottomStartX = startX + halfWidth * last - halfWidth;
    int bottomEndX = startX + sqrt(3) * radius * last
        + halfWidth * last + halfWidth;

    //Red arrow goes down along the left side
    drawArrow(leftEndX, leftEndY, leftStartX, leftStartY,
        redThick, 255, 0, 0);

    //Blue arrow goes right along the bottom
    drawArrow(bottomStartX, bottomY, bottomEndX, bottomY,
        blueThick, 0, 0, 255);
}

void HexRenderer::drawVerticalLine(int x, int y, int r, int g, int b,
        int length, int angle){
    //The width of the vertical line
    for (int t = 0; t < thickness; ++t){

        //The length of the vertical line
        for (int l = 0; l < length; ++l){

            //Set coordinates according to length, thickness,
            //and the angle we want to rotate the line
            double radianAngle = angle * (PI / 180);
            int yCoordinate = y + (l * cos(radianAngle));
            int xCoordinate = x + t;
            xCoordinate += l * sin(radianAngle);

            //Plot each pixel
            (*plotter).plotPixel(xCoordinate, yCoordinate, r, g, b);
        }
    }
}

void HexRenderer::drawHexTriangle(int x, int startY, int endY, 
    bool flipped, int r, int g, int b){
    
    int offset = 0;

    //We want to start the triangle a little bit farther from
    //the true edge of the hexagon to account for its outline
    int setY = startY + 0.5 * thickness;
    int setX = x + 0.5 * thickness;

    //Plot the top two points
    (*plotter).plotPixel(setX - (0.1 * thickness), setY, r, g, b);
    (*plotter).plotPixel(setX, setY, r, g, b);

    //The top triangle, going from lower y-value to higher y-value
    if (!flipped){
        while (setY < endY){
            ++setY;
            //We basically plot lines whose length is sqrt(3) times how far
            //down the triangle we are
            offset = sqrt(3) * (setY - startY) - (0.5 * thickness);
            for (int xCoord = setX - offset - (0.25 * thickness); xCoord <= setX + offset; ++xCoord){
                (*plotter).plotPixel(xCoord, setY, r, g, b);
            }
        }
    }
    //The bottom triangle, going from higher y-value to lower y-value
    else{
        while (setY > endY){
            --setY;
            offset = sqrt(3) * (startY - setY) - (0.5 * thickness);
            for (int xCoord = setX - offset - (0.25 * thickness); xCoord <= setX + offset; ++xCoord){
                (*plotter).plotPixel(xCoord, setY, r, g, b);
            }
        }
    }
}

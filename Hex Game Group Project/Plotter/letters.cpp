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

#include "Plotter/letters.h"

using namespace std;

void Letters::drawLetter(SDL_Plotter& plotter, char letter,
                         int xCord, int yCord, int size, int r, int g, int b) {
    
        
    string gridPixels;

    //basic alphabet/letters/symbols
    //a 1 represents a filled in pixel on the grid below
    //35 characters to represent a 7 * 5 grid to plot pixels
    if (letter == 'A') gridPixels = "01110100011000111111100011000110001";
    else if (letter == 'B') gridPixels = "11110100011000111110100011000111110";
    else if (letter == 'C') gridPixels = "01111100001000010000100001000001111";
    else if (letter == 'D') gridPixels = "11110100011000110001100011000111110";
    else if (letter == 'E') gridPixels = "11111100001000011110100001000011111";
    else if (letter == 'F') gridPixels = "11111100001000011110100001000010000";
    else if (letter == 'G') gridPixels = "01111100001000010111100011000101111";
    else if (letter == 'H') gridPixels = "10001100011000111111100011000110001";
    else if (letter == 'I') gridPixels = "11111001000010000100001000010011111";
    else if (letter == 'J') gridPixels = "00111000100001000010100101001001100";
    else if (letter == 'K') gridPixels = "10001100101010011000101001001010001";
    else if (letter == 'L') gridPixels = "10000100001000010000100001000011111";
    else if (letter == 'M') gridPixels = "10001110111010110101100011000110001";
    else if (letter == 'N') gridPixels = "10001110011010110011100011000110001";
    else if (letter == 'O') gridPixels = "01110100011000110001100011000101110";
    else if (letter == 'P') gridPixels = "11110100011000111110100001000010000";
    else if (letter == 'Q') gridPixels = "01110100011000110001101011001001101";
    else if (letter == 'R') gridPixels = "11110100011000111110101001001010001";
    else if (letter == 'S') gridPixels = "01111100001000001110000010000111110";
    else if (letter == 'T') gridPixels = "11111001000010000100001000010000100";
    else if (letter == 'U') gridPixels = "10001100011000110001100011000101110";
    else if (letter == 'V') gridPixels = "10001100011000110001100010101000100";
    else if (letter == 'W') gridPixels = "10001100011000110101101011010101010";
    else if (letter == 'X') gridPixels = "10001100010101000100010101000110001";
    else if (letter == 'Y') gridPixels = "10001100010101000100001000010000100";
    else if (letter == 'Z') gridPixels = "11111000010001000100010001000011111";
    else if (letter == '0') gridPixels = "01110100011001110101110011000101110";
    else if (letter == '1') gridPixels = "00100011000010000100001000010001110";
    else if (letter == '2') gridPixels = "01110100010000100010001000100011111";
    else if (letter == '3') gridPixels = "11110000010000101110000010000111110";
    else if (letter == '4') gridPixels = "00010001100101010010111110001000010";
    else if (letter == '5') gridPixels = "11111100001000011110000010000111110";
    else if (letter == '6') gridPixels = "01110100001000011110100011000101110";
    else if (letter == '7') gridPixels = "11111000010001000100010000100001000";
    else if (letter == '8') gridPixels = "01110100011000101110100011000101110";
    else if (letter == '9') gridPixels = "01110100011000101111000010000101110";
    else if (letter == ':') gridPixels = "00000001000010000000001000010000000";
    else if (letter == '-') gridPixels = "00000000000000011111000000000000000";
    else if (letter == '.') gridPixels = "00000000000000000000000000010000100";
    else if (letter == '!') gridPixels = "00100001000010000100001000000000100";
    else if (letter == '/') gridPixels = "00001000010001000100010001000010000";
    else if (letter ==  '\'') gridPixels = "00100001000000000000000000000000000";

    //read chars in groups of 5
    //interpret the string as the 7 * 5 grid mentioned
    //each row is 5 columns long
    for(int row = 0; row < 7; row++) {
     for(int col = 0; col < 5; col++) {
            if (!gridPixels.empty() && gridPixels[row * 5 + col] == '1') {
             //make each pixel larger using horizontal/vertical offsets
                                        //dependent on size variable
             for(int verticalOffset = 0; verticalOffset < size; verticalOffset++) {
               for(int horizontalOffset = 0; horizontalOffset < size; horizontalOffset++) {
                        plotter.plotPixel(xCord + col * size + horizontalOffset,
                                         yCord + row * size + verticalOffset,
                                         r, g, b);
                    }
                }
            }
        }
    }
}

void Letters::drawText(SDL_Plotter& plotter, string text,
                       int xCord, int yCord, int size, int r, int g, int b) {
    
     int n = text.size();
    //draw one letter at a time using a for loop
    for(int i = 0; i < n; i++) {
        drawLetter(plotter, text[i], xCord + i * 6 * size,
                   yCord, size, r, g, b);
    }
}

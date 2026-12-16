/*
* Authors: Samuel_Koehnlein, Brodie_Lawrence, 
* Kasiemobi_Ojiaku, Nahum_Eyasu, Tarun_Balasubramaniam
* 
* Project Title: Hex Game
* Course: CSI 3334
* Assignment Description:
*       Video game based on the classic board game Hex,
*       two players compete to try to create a continuous
*       row of tiles that cross the board, while blocking
*       the other players tiles.
*
* Due Date: 12/09/2026
* Date Created: 11/10/2026
* Date Last Modified: 11/12/2026
*/


/*
 * Data Abstraction:
 * 		HexTester for testing mode
 *      HexBoard, HexRenderer, Solver, HexGame are classes 
 *      used to run the game engine
 *      StartMenu, Player, PlayerPanel, SDL_Plotter& are classes 
 *      that are used to render the game
 * Input: 
 * 		The program takes mouse input to click on buttons on the user 
 *      interface and to select hex tiles to play the game. Console input 
 *      is done when executing the game, and typing in --test will run 
 *      the game in test mode.
 * Process:
 * 		The game first opens up a main menu where the user can 
 *      select a board size, then they are taken to the game itself,
 *      where the board and a tutorial are displayed.
 *      There are also additional interface components that show whose 
 *      turn it is, what the last move played was, and how many turns 
 *      have been completed in total.
 * Output: 
 * 		The renderer constantly outputs the state of the game once it
 *      has started, or the main menu if there is no game currently
 *      being played.
 * Assumptions: 
 * 		It is assumed that the board size and thickness that are input
 *      into the game board and the renderer are not negative, and that
 *      the resulting board will properly fit and be visible within the
 *      window.
 */

#include "Plotter/SDL_Plotter.h"
#include "Management/hexBoard.h"
#include "Management/hexGame.h"
#include "Management/player.h"
#include "Plotter/HexRenderer.h"
#include "Plotter/StartMenu.h"
#include "Plotter/PlayerPanel.h"
#include "Plotter/letters.h"
#include "Management/hexTester.h"
#include <string>
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
    int result = 0;

    if (argc > 1 && string(argv[1]) == "--test") {
        HexTester tester;

        if (!tester.run(cin, cout)) {
            result = 1;
        }
    }
    else {
        const int LOOP_DELAY = 10;
        bool done = false;
        bool onMenu = true;
        bool valid = false;
        int cellX = 0;
        int cellY = 0;
        int selectedSize = 7;
        int clickedSize = 0;
        point click;

        HexBoard board(7);
        HexRenderer renderer(board.getSquareSize(), 2, &board);
        Solver solver;
        HexGame game(board, solver);
        StartMenu menu;
        Player player;
        PlayerPanel panel;
        SDL_Plotter& plotter = *(renderer.plotter);

        //show the start menu first
        menu.draw(plotter, selectedSize);

        //While the game is running
        while (!done) {
            //Update and see if the player clicked X
            plotter.update();
            done = plotter.getQuit();

            //If the player clicks
            if (plotter.mouseClick()) {
                click = plotter.getMouseClick();

                //If we are on the main menu
                if (onMenu) {
                    //choose a board size or start playing
                    clickedSize = menu.clickedSize(click);

                    //If the player clicked on a button to 
                    //select the size, draw a border around the
                    //button to indicate it was selected.
                    if (clickedSize != 0) {
                        selectedSize = clickedSize;
                        menu.draw(plotter, selectedSize);
                    }

                    //If the player clicked play
                    else if (menu.clickedPlay(click)) {
                        game.reset(selectedSize);
                        game.addRandomObstacles();
                        renderer.setBoardSize(selectedSize);
                        onMenu = false;

                        panel.drawGame(plotter, renderer, game,
                                 player, panel, false);
                    }
                }
                else {
                    //Restart the game
                    if (panel.clickedRestart(click)) {

                        game.reset(selectedSize);
                        game.addRandomObstacles();

                        panel.drawGame(plotter, renderer, game,
                                 player, panel, false);
                    }

                    //If the player clicked the main menu button
                    else if (panel.clickedMenu(click)){
                        game.reset(selectedSize);
                        onMenu = true;
                        menu.draw(plotter, selectedSize);
                    }

                    else {
                        //Try to place a counter
                        valid = false;

                        //If the player clicked on a tile
                        if (renderer.renderToGamePos(
                                click, cellX, cellY)) {

                            //Try to insert a cell
                            valid = game.insertACell(
                                game.getCurrentPlayer(),
                                cellX, cellY);
                        }

                        panel.drawGame(plotter, renderer, game,
                                 player, panel, !valid);
                    }
                }
            }

            //Update to next frame
            plotter.Sleep(LOOP_DELAY);
        }
    }

    return result;
}

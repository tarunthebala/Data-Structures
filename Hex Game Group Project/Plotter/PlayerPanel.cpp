#include "Plotter/PlayerPanel.h"


void PlayerPanel::drawGame(SDL_Plotter& plotter, HexRenderer& renderer,
              HexGame& game, Player& player, PlayerPanel& panel,
              bool invalid){

    Letters letters;
    string label;
    int x, y;

    plotter.clear();
    renderer.drawHexBoard();
    renderer.drawPlacedTiles();
    renderer.drawDirectionArrows(game.getCurrentPlayer());

    player.update(game.getCurrentPlayer(), game.getWinner(),
                  game.getTurn());
    panel.draw(plotter, player);

    //draw Restart button
    for (y = 255; y < 305; y++) {
        for (x = 620; x < 780; x++) {
            plotter.plotPixel(x, y, 49, 119, 188);
        }
    }

    //draw Menu button
    for (y = 370; y < 420; y++){
        for (x = 30; x < 190; x++){
            plotter.plotPixel(x, y, 49, 119, 188);
        }
    }

    letters.drawText(plotter, "RESTART", 659, 273,
                     2, 255, 255, 255);

    letters.drawText(plotter, "MAIN MENU", 58, 388,
    2, 255, 255, 255);

    //display the most recent legal move
    if (!game.getHistory().empty()) {
        letters.drawText(plotter, "LAST MOVE", 30, 280,
                         2, 0, 0, 0);

        label = "ROW " + to_string(game.getHistory().back().row)
              + " COL " + to_string(game.getHistory().back().col);

        letters.drawText(plotter, label, 30, 300,
                         2, 0, 0, 0);
    }

    //show a message when a move is rejected
    if (invalid) {
        letters.drawText(plotter, "ILLEGAL MOVE", 30, 320,
                         2, 255, 0, 0);
    }
}

void PlayerPanel::draw(SDL_Plotter& plotter, const Player& player){
    StartMenu menu;
    Letters letters;

    
    //Top-left corner of the panel and the space between rows
    const int PANEL_X = 590;
    const int PANEL_Y = 20;
    const int ROW_HEIGHT = 80;
    const int LINE_HEIGHT = 22;

    const int TUTORIAL_X = 30;
    const int TUTORIAL_Y = 440;

    int playerNumber, rowY, red, blue;
    EColor color;
    string label;

    for (playerNumber = 1; playerNumber <= 2; playerNumber++) {
        rowY = PANEL_Y + (playerNumber - 1) * ROW_HEIGHT;

        //Use the same colors drawPlacedTiles uses
        color = player.getColor(playerNumber);
        red = (color == RED) ? 255 : 0;
        blue = (color == BLUE) ? 255 : 0;

        //The label for this player
        label = "PLAYER " + to_string(playerNumber);
        letters.drawText(plotter, label, PANEL_X, rowY,
                             2, 0, 0, 0);

        //The box to the right of the label has a black border
       menu.drawARectangle(plotter, PANEL_X + 108, rowY - 5,
                PANEL_X + 132, rowY + 19, 0, 0, 0);

        //Fill the box with the player's color if it is their
        //turn or they won, otherwise leave it empty
        if (player.getCurrentPlayer() == playerNumber ||
            player.getWinner() == playerNumber) {
       menu.drawARectangle(plotter, PANEL_X + 111, rowY - 2,
                    PANEL_X + 129, rowY + 16, red, 0, blue);
        }
        else {
      menu.drawARectangle(plotter, PANEL_X + 111, rowY - 2,
                        PANEL_X + 129, rowY + 16, 255, 255, 255);
        }

        //How many turns this player has finished
        label = "TURNS: " + to_string(player.getTurnCount(playerNumber));
        letters.drawText(plotter, label, PANEL_X, rowY + LINE_HEIGHT,
                             2, 0, 0, 0);

        //The direction this player moves
        letters.drawText(plotter, player.getDirection(playerNumber),
                             PANEL_X, rowY + 2 * LINE_HEIGHT, 2, red, 0, blue);
    }

    //The turn number for the whole game
    label = "TURN: " + to_string(player.getTurn());
    letters.drawText(plotter, label, PANEL_X, PANEL_Y + 2 * ROW_HEIGHT,
                         2, 0, 0, 0);

    //Show the winner once the game is over
    if (player.getWinner() != 0) {
        color = player.getColor(player.getWinner());
        red = (color == RED) ? 255 : 0;
        blue = (color == BLUE) ? 255 : 0;

        if (color == RED) {
            label = "RED WINS!";
        }
        else {
            label = "BLUE WINS!";
        }

        letters.drawText(plotter, label, PANEL_X,
                        PANEL_Y + 2 * ROW_HEIGHT + 24, 2,
                        red, 0, blue);
    }

    label = "HOW TO PLAY";
    letters.drawText(plotter, label, TUTORIAL_X, 
        TUTORIAL_Y - 10, 3, 255, 0, 0);
        
    label = "CLICK ON A TILE TO SELECT IT. PLAYER ONE IS RED";
    label += " AND PLAYER TWO";
    letters.drawText(plotter, label, TUTORIAL_X, TUTORIAL_Y 
        + LINE_HEIGHT, 2, 0, 0, 0);
        
    label = "BLUE. THE GOAL IS TO CONNECT TILES ACROSS THE";
    label += " BOARD IN THE";
    letters.drawText(plotter, label, TUTORIAL_X, TUTORIAL_Y 
        + 2 * LINE_HEIGHT, 2, 0, 0, 0);

    label = "DIRECTION INDICATED BY THE ARROWS THAT MATCH ";
    label += "THE PLAYER'S ";
    letters.drawText(plotter, label, TUTORIAL_X, TUTORIAL_Y 
        + 3 * LINE_HEIGHT, 2, 0, 0, 0);

    label = "COLOR. THE WINNER IS THE FIRST PLAYER TO BUILD";
    label += " A COMPLETE ";
    letters.drawText(plotter, label, TUTORIAL_X, TUTORIAL_Y
        + 4 * LINE_HEIGHT, 2, 0, 0, 0);
        
    label = "PATH ACROSS THE BOARD. BLACK TILES ARE OBSTACLES ";
    label += "AND CANNOT";
    letters.drawText(plotter, label, TUTORIAL_X, TUTORIAL_Y
        + 5 * LINE_HEIGHT, 2, 0, 0, 0);

    label = "BE USED BY EITHER PLAYER.";
    letters.drawText(plotter, label, TUTORIAL_X, TUTORIAL_Y
        + 6 * LINE_HEIGHT, 2, 0, 0, 0);
}

bool PlayerPanel::clickedRestart(point click) const{
    return (click.x >= 620 && click.x <= 780 &&
    click.y >= 255 && click.y <= 305);
}

bool PlayerPanel::clickedMenu(point click) const{
    return (click.x >= 30 && click.x <= 190 &&
    click.y >= 370 && click.y <= 420);
}

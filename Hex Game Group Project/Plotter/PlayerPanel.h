//Kasiemobi Ojiaku
#ifndef PLAYER_PANEL_H
#define PLAYER_PANEL_H

#include "Plotter/SDL_Plotter.h"
#include "Plotter/letters.h"
#include "Management/player.h"
#include <string>

#include "Plotter/HexRenderer.h"
#include "Management/hexGame.h"
#include "Plotter/StartMenu.h"

using namespace std;

class HexRenderer;
class HexGame;

class PlayerPanel {

public:

    //draw the board, player panel, game buttons
    void drawGame(SDL_Plotter& plotter, HexRenderer& renderer,
              HexGame& game, Player& player, PlayerPanel& panel,
              bool invalid);


//************************************************************
// description: draw player labels, color boxes, turn counts,*
//              directions, turn number, and winner          *
// return: void                                              *
// pre: player holds the latest values from HexGame          *
// post: panel is drawn in the top right of the window       *
//                                                           *
//************************************************************
    void draw(SDL_Plotter& plotter, const Player& player);

    bool clickedRestart(point click) const;

    bool clickedMenu(point click) const;


};

#endif

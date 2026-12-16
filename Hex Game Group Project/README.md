# CSI3334-HexGame
CSI 3334 Fall 2026 Hex Game using C++ and SDL_Plotter 4.0.

Cashion Coders

Samuel Koehnlein, Brodie Lawrence, Nahum Eyasu, Kasiemobi Ojiaku,Tarun Balasubramaniam


g++ 15.2 is used to compile the project.

Full Compile Command:
g++ -std=c++11 -Wall -Wextra -pedantic \
    -fsanitize=address \
    -fno-omit-frame-pointer \
    -I. -IPlotter main.cpp Cell/*.cpp Management/*.cpp Plotter/*.cpp -o hexgame \
    -lSDL3_mixer -lSDL3


After compiling:
    To run the graphical game, run this command: ./hexgame
    To run the test mode, run this command: ./hexgame --test


The left-mouse button is the only input control. It is used
to select tiles and click buttons. 

Limitations in our program:
    The screen size is fixed.
    
    Not all the hexagons are perfectly filled in. This is most
    likely due to rounding, since we use lots of floating point
    numbers such as sqrt(3) in our calculations of a pixel's
    coordinates.

Files included in our program:

    Cell:
        color.h
        hexCell.cpp
        hexCell.h
    
    Management:
        hexBoard.h
        hexBoard.cpp
        hexGame.h
        hexGame.cpp
        hexTester.h
        hexTester.cpp
        player.h
        player.cpp
        solver.h
        solver.cpp

    Plotter:
        HexRenderer.h
        HexRenderer.cpp
        letters.h
        letters.cpp
        PlayerPanel.h
        PlayerPanel.cpp
        StartMenu.h
        StartMenu.cpp
        SDL_Plotter.h
        SDL_Plotter.cpp

    main.cpp


    


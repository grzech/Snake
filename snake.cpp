/*
 * main.cpp
 *
 *  Created on: Jun 13, 2019
 *      Author: grzegorz
 */
#include <iostream>
#include "gamewindow.hpp"
#include "gameboard.hpp"
#include <string>

int main(int argc, char *argv[])
{
	gtk_init(&argc, &argv);
	GameBoard board;
	GameWindow snake_window("Snake", &board);
	board.refresh();
	snake_window.mainLoop();
}

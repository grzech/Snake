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
	GameWindow snake_window("Snake");
	snake_window.mainLoop();
}

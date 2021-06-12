/*
 * snakegame.cpp
 *
 *  Created on: Jul 30, 2019
 *      Author: grzegorz
 */

#include "snakegame.hpp"
#include "gameboard.hpp"
#include <iostream>

Snake::Snake(GameBoard *b, DIRECTION *dir) : Game(), board(b), direction(dir){};

void Snake::start(void)
{
	std::cout << "Game has been started" << std::endl;
	*dir = DIRECTION::None;
}

bool Snake::play(void)
{
	std::cout << "Game is ongoing"<< std::endl;
	if(*direction == DIRECTION::DOWN)
		return false;
	return true;
}

void Snake::end(void)
{
	std::cout << "Game finished" << std::endl;
}

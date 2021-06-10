/*
 * snakegame.hpp
 *
 *  Created on: Jul 30, 2019
 *      Author: grzegorz
 */

#ifndef SNAKEGAME_HPP_
#define SNAKEGAME_HPP_

#include "gameboard.hpp"
#include "game.hpp"

class Snake : Game
{
public:
	Snake(GameBoard *b, DIRECTION *dir);
private:
	void start(void);
	bool play(void);
	void end(void);
	GameBoard *board;
	DIRECTION *direction;
};



#endif /* SNAKEGAME_HPP_ */

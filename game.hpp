/*
 * Game.hpp
 *
 *  Created on: Oct 23, 2019
 *      Author: grzegorz
 */

#ifndef GAME_HPP_
#define GAME_HPP_

#include <thread>
#include "gameboard.hpp"
#include "display.hpp"
#include "snake.hpp"

class Game
{
public:
	Game(Display *disp, DIRECTION *dir, NamedLabel *score_widget);
	~Game();
protected:
	void start(void);
	bool play(void);
	void end(void);
private:
	GameBoard board;
	Display *display;
	static void run(Game *self_ptr);
	std::thread run_thread;
	DIRECTION *direction;
	bool move(DIRECTION dir);
	Snake snake;
	void printSnake(GameBoard& b);
	int64_t period;
	uint16_t food_gathered;
	uint16_t score;
	uint8_t level;
	NamedLabel *score_display;
};


#endif /* GAME_HPP_ */

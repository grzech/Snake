/*
 * snake.hpp
 *
 *  Created on: Aug 17, 2020
 *      Author: grzegorz
 */

#ifndef SNAKE_HPP_
#define SNAKE_HPP_

//#include "gameboard.hpp"

#include <cstdlib>
#include "gameboard.hpp"
#include <queue>
#include <utility>

class Snake
{
public:
	Snake(size_t x, size_t y);
	void move(size_t c, size_t y, bool grow);
	void print(GameBoard &b);
	std::pair<int, int> getHead(void){ return body.front(); };
	bool is_in_body(int x, int y);
private:
	std::deque<std::pair<int, int>> body;
};

#endif /* SNAKE_HPP_ */

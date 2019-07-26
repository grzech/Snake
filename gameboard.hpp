/*
 * gameboard.hpp
 *
 *  Created on: Jul 23, 2019
 *      Author: grzegorz
 */

#ifndef GAMEBOARD_HPP_
#define GAMEBOARD_HPP_

#include "gui.hpp"
#include <array>
#include <map>
#include <string>

#define BOARD_WIDTH 40
#define BOARD_HEIGHT 20

enum class BOARD_FIELDS
{
	WALL,
	HEAD,
	SEGMENT,
	EMPTY,
	FOOD
};

class GameBoard : public Label
{
	public:
		GameBoard(void);
		void refresh(void);
	private:
		typedef std::array<BOARD_FIELDS, BOARD_WIDTH> Line_t;
		std::array<Line_t, BOARD_HEIGHT> board;
		std::string translateLine(Line_t line);
		std::string translateBoard(void);
};

#endif /* GAMEBOARD_HPP_ */

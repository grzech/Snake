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

enum class DIRECTION
{
	LEFT,
	RIGHT,
	UP,
	DOWN,
	None
};

typedef std::array<BOARD_FIELDS, BOARD_WIDTH> Line_t;
typedef std::array<Line_t, BOARD_HEIGHT> Board_t;

class GameBoard
{
	public:
		GameBoard(void);
		GameBoard(GameBoard &source_board);
		bool putToken(BOARD_FIELDS token, size_t row, size_t col);
		bool removeToken(size_t row, size_t col);
		BOARD_FIELDS getToken(size_t row, size_t col) { return board[row][col]; };
		Board_t* getBoard() {return &board; };
	protected:
		Board_t board;
	private:
};

#endif /* GAMEBOARD_HPP_ */

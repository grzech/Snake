/*
 * gameboard.cpp
 *
 *  Created on: Jul 23, 2019
 *      Author: grzegorz
 */

#include "gameboard.hpp"
#include "iostream"

GameBoard::GameBoard(void)
{
	for(auto row=0u; row<BOARD_HEIGHT; ++row)
	{
		for(auto col=0u; col<BOARD_WIDTH; ++col)
		{
			board[row][col] = BOARD_FIELDS::EMPTY;
		}
	}
}

GameBoard::GameBoard(GameBoard &source_board)
{
	for(auto row=0u; row<BOARD_HEIGHT; ++row)
	{
		for(auto col=0u; col<BOARD_WIDTH; ++col)
		{
			board[row][col] = source_board.getToken(row, col);
		}
	}
}

bool GameBoard::putToken(BOARD_FIELDS token, size_t row, size_t col)
{
	bool ret = false;

	if(row >= 0 && row < BOARD_HEIGHT-1 &&
	   col >= 0 && col < BOARD_WIDTH-1)
	{
		if(board[row][col] != BOARD_FIELDS::WALL)
		{
			board[row][col] = token;
			ret = true;
		}
	}

	return ret;
}

bool GameBoard::removeToken(size_t row, size_t col)
{
	bool ret = false;
	if(row >= 0 && row < BOARD_HEIGHT &&
	   col >= 0 && col < BOARD_WIDTH)
	{
		board[row][col] = BOARD_FIELDS::EMPTY;
		ret = true;
	}

	return ret;
}

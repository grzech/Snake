/*
 * gameboard.cpp
 *
 *  Created on: Jul 23, 2019
 *      Author: grzegorz
 */

#include "gameboard.hpp"
#include "iostream"

std::map<BOARD_FIELDS, char> board_tokens = {
		{BOARD_FIELDS::WALL, '#'}, {BOARD_FIELDS::EMPTY, ' '}, {BOARD_FIELDS::HEAD, '@'}, {BOARD_FIELDS::SEGMENT, 'o'}, {BOARD_FIELDS::FOOD, '*'}
};

GameBoard::GameBoard(void) : Label("Start Text", 9, "DejaVu Sans Mono")
{
	for(auto row=0u; row<BOARD_HEIGHT; ++row)
	{
		for(auto col=0u; col<BOARD_WIDTH; ++col)
		{
			board[row][col] = BOARD_FIELDS::EMPTY;
		}
	}

	board[BOARD_HEIGHT/2][BOARD_WIDTH/2] = BOARD_FIELDS::HEAD;
}

void GameBoard::refresh(void)
{
	setText(translateBoard() );
}

std::string GameBoard::translateLine(Line_t line)
{
	std::string edge(1, board_tokens[BOARD_FIELDS::WALL]);
	std::string ret(edge);

	for(auto field : line)
	{
		ret += board_tokens[field];
	}

	return ret + edge + "\n";
}

std::string GameBoard::translateBoard(void)
{
	std::string vertical_line(BOARD_WIDTH+2, board_tokens[BOARD_FIELDS::WALL]);
	std::string ret(vertical_line + "\n");

	for(auto line : board)
	{
		ret += translateLine(line);
	}

	return ret + vertical_line;
}

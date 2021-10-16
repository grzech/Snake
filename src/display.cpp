/*
 * display.cpp
 *
 *  Created on: Oct 24, 2019
 *      Author: grzegorz
 */

#include "display.hpp"
#include <map>

std::map<BOARD_FIELDS, char> board_tokens = {
		{BOARD_FIELDS::WALL, '#'}, {BOARD_FIELDS::EMPTY, ' '}, {BOARD_FIELDS::HEAD, '@'},
		{BOARD_FIELDS::SEGMENT, 'o'}, {BOARD_FIELDS::FOOD, '*'}
};

Display::Display() : Label("", 14, "DejaVu Sans Mono") {};

std::string Display::translateLine(Line_t *line)
{
	std::string edge(1, board_tokens[BOARD_FIELDS::WALL]);
	std::string ret(edge);

	for(auto field : *line)
	{
		ret += board_tokens[field];
	}

	return ret + edge + "\n";
}

std::string Display::translateBoard(Board_t *board)
{
	std::string vertical_line(BOARD_WIDTH+2, board_tokens[BOARD_FIELDS::WALL]);
	std::string ret(vertical_line + "\n");

	for(auto line : *board)
	{
		ret += translateLine(&line);
	}

	return ret + vertical_line;
}

void Display::refresh(Board_t *board)
{
	setText(translateBoard(board) );
}

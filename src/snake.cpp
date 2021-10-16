/*
 * snake.cpp
 *
 *  Created on: Aug 17, 2020
 *      Author: grzegorz
 */

#include "snake.hpp"
#include <iostream>
#include <algorithm>

Snake::Snake(size_t x, size_t y)
{
	body.push_front({x, y});
}

void Snake::move(size_t x, size_t y, bool grow)
{
	body.push_front({x, y});
	if(!grow)
	{
		body.pop_back();
	}
}

void Snake::print(GameBoard &b)
{
	b.putToken(BOARD_FIELDS::HEAD, body[0].second, body[0].first);
	for(auto i=1u; i<body.size(); ++i)
	{
		b.putToken(BOARD_FIELDS::SEGMENT, body[i].second, body[i].first);
	}
}

bool Snake::is_in_body(int x, int y)
{
	bool ret = false;

	for(auto elem : body)
	{
		if(elem.first == x && elem.second == y)
		{
			ret = true;
			break;
		}
	}
	return ret;
}

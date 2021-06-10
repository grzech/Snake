/*
 * game.cpp
 *
 *  Created on: Oct 23, 2019
 *      Author: grzegorz
 */

#include <game.hpp>
#include <iostream>
#include <cstdlib>

Game::Game(Display *disp, DIRECTION *dir) :
		   board(), display(disp), direction(dir), snake(BOARD_WIDTH/2, BOARD_HEIGHT/2)
{
	run_thread = std::thread(Game::run, this);
}

void Game::run(Game *self_ptr)
{
	self_ptr->start();
	while(self_ptr->play() )
	{
		std::this_thread::sleep_for(std::chrono::milliseconds(200));
	}
	self_ptr->end();
}

void Game::start(void)
{
	std::cout << "Starting game thread" << std::endl;
	board.putToken(BOARD_FIELDS::FOOD, 5, 5);
}

void Game::end(void)
{
	std::cout << "Ending game thread" << std::endl;
}

bool Game::play(void)
{
	bool ret = move(*direction);

	return ret;
}

Game::~Game(void)
{
	run_thread.join();
	delete(&run_thread);
}

bool Game::move(DIRECTION dir)
{
	bool ret = false;
	size_t old_x = snake.getHead().first;
	size_t old_y = snake.getHead().second;
	std::cout << "old head is " << old_x << "; " << old_y << std::endl;
	size_t new_x = 0;
	size_t new_y = 0;

	switch(dir)
	{
		case DIRECTION::LEFT:
			std::cout << "Move Left" << std::endl;
			new_x = old_x - 1;
			new_y = old_y;
			break;
		case DIRECTION::RIGHT:
			std::cout << "Move Right" << std::endl;
			new_x = old_x + 1;
			new_y = old_y;
			break;
		case DIRECTION::UP:
			std::cout << "Move Up" << std::endl;
			new_x = old_x;
			new_y = old_y - 1;
			break;
		case DIRECTION::DOWN:
			std::cout << "Move Down" << std::endl;
			new_x = old_x;
			new_y = old_y + 1;
			break;
		case DIRECTION::None:
			std::cout << "Unknown direction" << std::endl;
			new_x = old_x;
			new_y = old_y;
			break;
		default:
			break;
	}

	std::cout << "new head is " << new_x << "; " << new_y << std::endl;

	if(new_x > BOARD_WIDTH  || new_x < 0 ||
	   new_y > BOARD_HEIGHT || new_y < 0 ||
	   (snake.is_in_body(new_x, new_y)) && dir != DIRECTION::None)

	{
		ret = false;
	}
	else
	{
		GameBoard temp_board(board);
		BOARD_FIELDS token = temp_board.getToken(new_y, new_x);
		if(token == BOARD_FIELDS::SEGMENT || token == BOARD_FIELDS::WALL)
		{
			ret = false;
		}
		else
		{
			bool grow = false;

			if(token == BOARD_FIELDS::FOOD)
			{
				board.putToken(BOARD_FIELDS::EMPTY, new_y, new_x);
				grow = true;
			}

			snake.move(new_x, new_y, grow);
			snake.print(temp_board);
			if(grow)
			{
				size_t food_x, food_y;
				do
				{
					food_x = std::rand() % BOARD_WIDTH;
					food_y = std::rand() % BOARD_HEIGHT;
				}
				while(BOARD_FIELDS::EMPTY != temp_board.getToken(food_y, food_x));

				board.putToken(BOARD_FIELDS::FOOD, food_y, food_x);
			}
			std::cout << temp_board.getBoard() << std::endl;
			display->refresh(temp_board.getBoard() );
			ret = true;
		}
	}

	return ret;
}


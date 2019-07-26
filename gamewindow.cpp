/*
 * gameboard.cpp
 *
 *  Created on: Jul 9, 2019
 *      Author: grzegorz
 */

#include "gamewindow.hpp"

void GameWindow::startButtonCallback(Widget *button, void *label)
{
	NamedLabel *lbl = static_cast<NamedLabel*>(label);
	std::string player_name;
	PromptWindow player_prompt("Player name", "Please enter your name", "OK", &player_name);
	lbl->setText(player_name);
}

GameWindow::GameWindow(std::string name, Widget *game_board)
				:	Window(name),
					board(game_board),
					player(NamedLabel("Player", "") ),
					score(NamedLabel("Score", "0") ),
					start(ActionButton("Start", &GameWindow::startButtonCallback, static_cast<void*>(&player) ) )
{
	setDimensionsHomogeneous(false, false);
	addWidget(board, 0, 0, 24, 1);
	addWidget(&start, 0, 1);
	start.setAlignment(WIDGET_LOCATION_TOP_CENTER);
	addWidget(&player, 1, 1);
	player.setAlignment(WIDGET_LOCATION_TOP_CENTER);
	addWidget(&score, 2, 1);
	score.setAlignment(WIDGET_LOCATION_TOP_CENTER);
	show();
}

/*
 * gameboard.cpp
 *
 *  Created on: Jul 9, 2019
 *      Author: grzegorz
 */

#include "gamewindow.hpp"
#include "game.hpp"

Game *game;
DIRECTION current_direction = DIRECTION::None;

gboolean keyboard_callback(GtkWidget *widget, GdkEventKey *key, gpointer data)
{
	static DIRECTION prev_dir = DIRECTION::None;

	prev_dir = current_direction;
	switch(key->keyval)
	{
		case GDK_KEY_Up:
			if(prev_dir == DIRECTION::DOWN){
				current_direction = prev_dir;
			}else{
				current_direction = DIRECTION::UP;
			}
			break;
		case GDK_KEY_Down:
			if(prev_dir == DIRECTION::UP){
				current_direction = prev_dir;
			}else{
				current_direction = DIRECTION::DOWN;
			}
			break;
		case GDK_KEY_Right:
			if(prev_dir == DIRECTION::LEFT){
				current_direction = prev_dir;
			}else{
				current_direction = DIRECTION::RIGHT;
			}
			break;
		case GDK_KEY_Left:
			if(prev_dir == DIRECTION::RIGHT){
				current_direction = prev_dir;
			}else{
				current_direction = DIRECTION::LEFT;
			}
			break;
		default:
			break;
	}
	return true;
}

void GameWindow::startButtonCallback(Widget *button, void *param)
{
	GameWindow *window = static_cast<GameWindow*>(param);
	std::string player_name;
	PromptWindow player_prompt("Player name", "Please enter your name", "OK", &player_name);
	if(player_name == "Aida")
	{
		player_name = "Mój ukochany Aidziaczek";
	}
	window->setPlayerName(player_name);
	std::cout << "#######################################" << std::endl << "Create Snake" << std::endl;
	game = new Game(window->board, &current_direction, &window->score);
}

GameWindow::GameWindow(std::string name)
				:	Window(name),
					player(NamedLabel("Player", "") ),
					score(NamedLabel("Score", "0") ),
					start(ActionButton("Start", &GameWindow::startButtonCallback, static_cast<void*>(this) ) ),
					board(new(Display))
{
	setDimensionsHomogeneous(false, false);
	addWidget(board, 0, 0, 24, 1);
	addWidget(&start, 0, 1);
	start.setAlignment(WIDGET_LOCATION_TOP_CENTER);
	addWidget(&player, 1, 1);
	player.setAlignment(WIDGET_LOCATION_TOP_CENTER);
	addWidget(&score, 2, 1);
	score.setAlignment(WIDGET_LOCATION_TOP_CENTER);

	gtk_widget_add_events(getHandler(), GDK_KEY_PRESS_MASK);
	g_signal_connect(G_OBJECT(getHandler()), "key_press_event", G_CALLBACK(keyboard_callback), static_cast<gpointer>(board) );
	show();
}

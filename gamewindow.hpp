/*
 * gamewindow.hpp
 *
 *  Created on: Jul 9, 2019
 *      Author: grzegorz
 */

#ifndef GAMEWINDOW_HPP_
#define GAMEWINDOW_HPP_

#include "gui.hpp"
#include <string>

class GameWindow : public Window
{
	static void startButtonCallback(Widget *button, void *label);
public:
	GameWindow(std::string name, Widget *board);
	void updateScore(unsigned score){ this->score.setText(std::to_string(score) ); };
private:
	NamedLabel player, score;
	ActionButton start;
	void setNewPlayer(void);
	Widget *board;
};

#endif /* GAMEWINDOW_HPP_ */

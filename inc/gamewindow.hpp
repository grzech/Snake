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
#include "display.hpp"
#include "highscore.hpp"

class GameWindow : public Window
{
public:
	GameWindow(std::string name);
	void setPlayerName(std::string name){ player.setText(name); };
private:
	static void startButtonCallback(Widget *button, void *label);
	static void updateScore(int score);
	static GameWindow *static_this;

	void displayScore(void) { score.setText(highscore.print(true)); };
	void setNewPlayer(void);

	NamedLabel player, score;
	ActionButton start;
	Display *board;
	HighScoreList highscore;
};

#endif /* GAMEWINDOW_HPP_ */

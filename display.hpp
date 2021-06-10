/*
 * display.hpp
 *
 *  Created on: Oct 24, 2019
 *      Author: grzegorz
 */

#ifndef DISPLAY_HPP_
#define DISPLAY_HPP_

#include "label.hpp"
#include "gameboard.hpp"

class Display : public Label
{
public:
	Display();
	void refresh(Board_t *board);
private:
	std::string translateLine(Line_t *line);
	std::string translateBoard(Board_t *board);
};


#endif /* DISPLAY_HPP_ */

/*
 * textview.hpp
 *
 *  Created on: Jul 23, 2019
 *      Author: grzegorz
 */

#ifndef GUI_TEXTVIEW_HPP_
#define GUI_TEXTVIEW_HPP_

#include "gui.hpp"

class TextView : public Widget
{
public:
	TextView(void);
	void insertText(unsigned position, std::string text);
	void insertText(std::string text);
private:
	unsigned text_length;
	GtkTextBuffer *buffer;
	GtkTextIter iterator;
};



#endif /* GUI_TEXTVIEW_HPP_ */

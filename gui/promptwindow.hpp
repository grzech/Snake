/*
 * promptwindow.hpp
 *
 *  Created on: Jul 2, 2019
 *      Author: grzegorz
 */

#ifndef GUI_PROMPTWINDOW_HPP_
#define GUI_PROMPTWINDOW_HPP_

#include "gui.hpp"
#include <string>

class PromptWindow : public Window
{
public:
	PromptWindow(std::string title, std::string prompt, std::string button_text, std::string *ret_val);
protected:
	std::string *return_value;
	ActionButton button;
	Label label;
	Entry entry;
	friend void prompt_btn_callback(Widget *widget, void *arg);
};

#endif /* GUI_PROMPTWINDOW_HPP_ */

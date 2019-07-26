/*
 * promptwindow.cpp
 *
 *  Created on: Jul 2, 2019
 *      Author: grzegorz
 */

#include "promptwindow.hpp"

void prompt_btn_callback(Widget *widget, void *arg)
{
	auto window = static_cast<PromptWindow*>(arg);
	*window->return_value = window->entry.getText();
	window->close();
}

PromptWindow::PromptWindow(std::string title, std::string prompt, std::string button_text, std::string *ret_val)
							: Window(title), label(Label(prompt, 26)), return_value(ret_val),
							  button(ActionButton(button_text, prompt_btn_callback, static_cast<void*>(this) ) ),
							  entry(Entry())
{
	addWidget(&label, 0, 0, 1, 5);
	addWidget(&entry, 1, 1, 1, 3);
	addWidget(&button, 2, 2);
	show();
	mainLoop();
}

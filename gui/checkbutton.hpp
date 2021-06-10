/*
 * checkbutton.hpp
 *
 *  Created on: Jul 8, 2019
 *      Author: grzegorz
 */

#ifndef GUI_CHECKBUTTON_HPP_
#define GUI_CHECKBUTTON_HPP_

#include "gui.hpp"
#include <string>

class CheckButton : public Widget
{
public:
	CheckButton(std::string label) : Widget(gtk_check_button_new_with_label(label.c_str() ) ) {};
	CheckButton(std::string label, void (*clbk_func)(Widget*, void*), void *arg)
		:	Widget(gtk_check_button_new_with_label(label.c_str() ) )
	{
		bind(EVENTS::PRESS_BUTTON, clbk_func, arg);
	};
	bool getStatus(void){ return static_cast<bool>(gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(getHandler() ) ) ); };
	void setStatus(bool active){ gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(getHandler() ), static_cast<gboolean>(active) ); };
	void setLabel(std::string text) { gtk_button_set_label(GTK_BUTTON(getHandler() ), text.c_str() ); };
};

#endif /* GUI_CHECKBUTTON_HPP_ */

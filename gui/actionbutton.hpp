/*
 * actionbutton.hpp
 *
 *  Created on: Jun 25, 2019
 *      Author: grzegorz
 */

#ifndef ACTIONBUTTON_HPP_
#define ACTIONBUTTON_HPP_

#include "gtk/gtk.h"
#include "string"

class ActionButton : public Widget
{
public:
	ActionButton(std::string name, void(*callback)(Widget*, void*) , void *callback_arg) : Widget(gtk_button_new_with_label(name.c_str() ) )
	{
		bind(EVENTS::PRESS_BUTTON, callback, callback_arg);
	};
};


#endif /* ACTIONBUTTON_HPP_ */

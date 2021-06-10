/*
 * entry.hpp
 *
 *  Created on: Jul 6, 2019
 *      Author: grzegorz
 */

#ifndef GUI_ENTRY_HPP_
#define GUI_ENTRY_HPP_

#include "widget.hpp"
#include <string>

class Entry : public Widget
{
public:
	Entry() : Widget(gtk_entry_new() ) {};
	std::string getText(void){ return std::string(gtk_entry_get_text(GTK_ENTRY(getHandler() ) ) ); };
	void setText(std::string txt){ gtk_entry_set_text(GTK_ENTRY(getHandler() ), txt.c_str() ); };
};


#endif /* GUI_ENTRY_HPP_ */

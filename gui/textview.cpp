/*
 * textview.cpp
 *
 *  Created on: Jul 23, 2019
 *      Author: grzegorz
 */

#include "textview.hpp"

TextView::TextView(void) :	Widget(gtk_text_view_new()),
							text_length(0),
							buffer(gtk_text_view_get_buffer(GTK_TEXT_VIEW(getHandler() ) ) )
{
	gtk_text_view_get_iter_at_position()(buffer, &iterator, 0);
}

void TextView::insertText(unsigned position, std::string text)
{
	gtk_text_view_get_iter_at_offset(buffer, &iterator, position);
	insertText(text);
}

void TextView::insertText(std::string text)
{
	gtk_text_buffer_insert(buffer, &iterator, text.c_str(text), -1);
}

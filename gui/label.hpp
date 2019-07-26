/*
 * label.hpp
 *
 *  Created on: Jul 2, 2019
 *      Author: grzegorz
 */

#ifndef GUI_LABEL_HPP_
#define GUI_LABEL_HPP_

#include <string>
#include "gtk/gtk.h"
#include "widget.hpp"

class Label : public Widget
{
public:
	Label(std::string text, size_t f_size=10, std::string f_type="Consolas") :	Widget(gtk_label_new(text.c_str() ) ),
																				text(text),
																				font_size(f_size),
																				font_type(f_type + ' ')
	{ print(); };
	void setText(std::string txt){ text = txt; print(); };
	auto getText(void){ return text; };
	void setFontSize(size_t size) { font_size = size; print(); };
	auto getFontSize(void) {return font_size;};
	void increaseFontSize(size_t inc=1){font_size += inc; print(); };
private:
	void print(void)
	{
		auto txt = "<span font='" + font_type + std::to_string(font_size) + "'>" + text + "</span>";
		gtk_label_set_markup(GTK_LABEL(getHandler()), txt.c_str());
	};
	std::string text;
	std::string font_type;
	size_t font_size;
};




#endif /* GUI_LABEL_HPP_ */

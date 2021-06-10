/*
 * namedlabel.hpp
 *
 *  Created on: Jun 24, 2019
 *      Author: grzegorz
 */
#include <string>
#include "gtk/gtk.h"
#include "widget.hpp"

class NamedLabel : public Frame
{
public:
	NamedLabel(std::string name, std::string txt="") :	Frame(name),
														label(Label(txt) )
	{
		addGrid();
		addWidget(&label);
	};
	void setText(std::string txt){ label.setText(txt); };
	std::string getText(void){ return label.getText(); };
private:
	Label label;
};


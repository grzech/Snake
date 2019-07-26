/*
 * widget.hpp
 *
 *  Created on: Jun 26, 2019
 *      Author: grzegorz
 */

#ifndef WIDGET_HPP_
#define WIDGET_HPP_

#include "gtk/gtk.h"
#include <iostream>

class Widget;

typedef void (*Callback_Function_T)(Widget*, void*);

enum class EVENTS
{
	CLOSE_WINDOW,
	PRESS_BUTTON,
	KEYBOARD_PRESS
} Events_t;

typedef enum
{
	WIDGET_LOCATION_TOP_LEFT,
	WIDGET_LOCATION_TOP_CENTER,
	WIDGET_LOCATION_TOP_RIGHT,
	WIDGET_LOCATION_TOP_FILL,
	WIDGET_LOCATION_MIDDLE_LEFT,
	WIDGET_LOCATION_MIDDLE_CENTER,
	WIDGET_LOCATION_MIDDLE_RIGHT,
	WIDGET_LOCATION_MIDDLE_FILL,
	WIDGET_LOCATION_BOTTOM_LEFT,
	WIDGET_LOCATION_BOTTOM_CENTER,
	WIDGET_LOCATION_BOTTOM_RIGHT,
	WIDGET_LOCATION_BOTTOM_FILL,
	WIDGET_LOCATION_FILL_LEFT,
	WIDGET_LOCATION_FILL_CENTER,
	WIDGET_LOCATION_FILL_RIGHT,
	WIDGET_LOCATION_FILL_FILL,
} Positions_t;

class Widget
{
public:
	Widget(GtkWidget *widget) : handler(widget) {};
	void bind(Events_t event, Callback_Function_T callback, void *argument);
	void addWidget(Widget *widget, size_t row=0, size_t col=0, size_t row_span=1, size_t col_span=1);
	void setAlignment(Positions_t pos);
protected:
	GtkWidget* getHandler(void) { return handler; };
	void setHandler(GtkWidget *container) { handler = container; };
	void addGrid(size_t row_spacing=5, size_t column_spacing=5);
	void setDimensionsHomogeneous(bool row, bool col);
private:
	GtkWidget *handler;
	GtkWidget *grid = NULL;
	Callback_Function_T callback_function = NULL;
	void *callback_argument = NULL;
	friend void event_callback(GtkWidget *handler);
};

#endif /* WIDGET_HPP_ */

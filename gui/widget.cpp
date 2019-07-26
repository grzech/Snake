/*
 * widget.cpp
 *
 *  Created on: Jun 29, 2019
 *      Author: grzegorz
 */

#include "widget.hpp"
#include <map>
#include <iostream>
#include <string>
#include <utility>

std::map<GtkWidget*, Widget*> callback_handlers;
const std::map<Events_t, std::string> events =	{
												{EVENTS::CLOSE_WINDOW, "destroy"},
												{EVENTS::PRESS_BUTTON, "clicked"},
												{EVENTS::KEYBOARD_PRESS, "key_press_event"}
												};

const std::map<Positions_t, std::pair<GtkAlign, GtkAlign> > widget_position =	{
														{WIDGET_LOCATION_TOP_LEFT,		{GTK_ALIGN_START,	GTK_ALIGN_START}	},
														{WIDGET_LOCATION_TOP_CENTER,	{GTK_ALIGN_START,	GTK_ALIGN_CENTER}	},
														{WIDGET_LOCATION_TOP_RIGHT,		{GTK_ALIGN_START,	GTK_ALIGN_END}		},
														{WIDGET_LOCATION_TOP_FILL,		{GTK_ALIGN_START,	GTK_ALIGN_FILL}		},
														{WIDGET_LOCATION_MIDDLE_LEFT,	{GTK_ALIGN_CENTER,	GTK_ALIGN_START}	},
														{WIDGET_LOCATION_MIDDLE_CENTER,	{GTK_ALIGN_CENTER,	GTK_ALIGN_CENTER}	},
														{WIDGET_LOCATION_MIDDLE_RIGHT,	{GTK_ALIGN_CENTER,	GTK_ALIGN_END}		},
														{WIDGET_LOCATION_MIDDLE_FILL,	{GTK_ALIGN_CENTER,	GTK_ALIGN_FILL}		},
														{WIDGET_LOCATION_BOTTOM_LEFT,	{GTK_ALIGN_END,		GTK_ALIGN_START}	},
														{WIDGET_LOCATION_BOTTOM_CENTER,	{GTK_ALIGN_END,		GTK_ALIGN_CENTER}	},
														{WIDGET_LOCATION_BOTTOM_RIGHT,	{GTK_ALIGN_END,		GTK_ALIGN_END}		},
														{WIDGET_LOCATION_BOTTOM_FILL,	{GTK_ALIGN_END,		GTK_ALIGN_FILL}		},
														{WIDGET_LOCATION_FILL_LEFT,		{GTK_ALIGN_FILL,	GTK_ALIGN_START}	},
														{WIDGET_LOCATION_FILL_CENTER,	{GTK_ALIGN_FILL,	GTK_ALIGN_CENTER}	},
														{WIDGET_LOCATION_FILL_RIGHT,	{GTK_ALIGN_FILL,	GTK_ALIGN_END}		},
														{WIDGET_LOCATION_FILL_FILL,		{GTK_ALIGN_FILL,	GTK_ALIGN_FILL}		}
														};

void event_callback(GtkWidget *handler)
{
	auto widget = callback_handlers[handler];

	if(widget->callback_function == NULL)
	{
		std::cout << "ERROR: Callback function wasn't properly initialized" << std::endl;
		return;
	}

	widget->callback_function(widget, widget->callback_argument);
}

void event_callback(GtkWidget *handler, GdkEventKey *event, gpointer data)
{
	auto widget = callback_handlers[handler];

	if(widget->callback_function == NULL)
	{
		std::cout << "ERROR: Callback function wasn't properly initialized" << std::endl;
		return;
	}

	widget->callback_function(widget, widget->callback_argument);
}

void Widget::bind(Events_t event, Callback_Function_T callback, void *argument)
{
	callback_function = callback;
	callback_argument = argument;
	callback_handlers[handler] = this;
	g_signal_connect(handler, events.at(event).c_str(), G_CALLBACK(&event_callback), NULL);
}

void Widget::addWidget(Widget *widget, size_t row, size_t col, size_t row_span, size_t col_span)
{
	if(grid == NULL)
	{
		std::cout << "ERROR: grid container wasn't properly initialized" << std::endl;
		return;
	}
	gtk_grid_attach(GTK_GRID(grid), widget->getHandler(), col, row, col_span, row_span);
};

void Widget::addGrid(size_t row_spacing, size_t column_spacing)
{
	 grid = gtk_grid_new(); gtk_container_add(GTK_CONTAINER(handler), grid);
	 gtk_widget_set_margin_start(grid, column_spacing);
	 gtk_widget_set_margin_end(grid, column_spacing);
	 gtk_widget_set_margin_top(grid, row_spacing);
	 gtk_widget_set_margin_bottom(grid, row_spacing);
	 gtk_grid_set_column_spacing(GTK_GRID(grid), column_spacing);
	 gtk_grid_set_row_spacing(GTK_GRID(grid), row_spacing);
}

void Widget::setDimensionsHomogeneous(bool row, bool col)
{
	gtk_grid_set_row_homogeneous(GTK_GRID(grid), row);
	gtk_grid_set_column_homogeneous(GTK_GRID(grid), col);
}

void Widget::setAlignment(Positions_t pos)
{
	gtk_widget_set_valign(getHandler(), widget_position.at(pos).first);
	gtk_widget_set_halign(getHandler(), widget_position.at(pos).second);
}

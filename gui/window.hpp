/*
 * window.hpp
 *
 *  Created on: Jun 23, 2019
 *      Author: grzegorz
 */

#ifndef WINDOW_HPP_
#define WINDOW_HPP_

#include <gtk/gtk.h>
#include <string>
#include "widget.hpp"

class Window : public Widget
{
public:
	Window(std::string name) : Widget(gtk_window_new(GTK_WINDOW_TOPLEVEL))
	{
		gtk_window_set_title(GTK_WINDOW(getHandler()), name.c_str());
		addGrid();
		g_signal_connect(getHandler(), "destroy", G_CALLBACK(gtk_main_quit), NULL);
	};
	void show(void){ gtk_widget_show_all(getHandler() ); };
	void mainLoop(void){ gtk_main(); };
	void close(void){ gtk_window_close(GTK_WINDOW(getHandler() ) ); };
};

#endif /* WINDOW_HPP_ */

/*
 * frame.hpp
 *
 *  Created on: Jul 7, 2019
 *      Author: grzegorz
 */

#ifndef GUI_FRAME_HPP_
#define GUI_FRAME_HPP_

#include <gtk/gtk.h>
#include <string>
#include <map>

class Frame : public Widget
{
public:
	Frame(std::string name, GtkShadowType style=GTK_SHADOW_ETCHED_IN) : Widget(gtk_frame_new(name.c_str() ) )
		{ setStyle(style); };
	std::string getName(void){ return std::string(gtk_frame_get_label(GTK_FRAME(getHandler() ) ) ); };
	void setName(std::string name){ gtk_frame_set_label(GTK_FRAME(getHandler() ), name.c_str() ); };
	void setStyle(GtkShadowType style){ gtk_frame_set_shadow_type(GTK_FRAME(getHandler() ), style); };
};

#endif /* GUI_FRAME_HPP_ */

/*
 * image.hpp
 *
 *  Created on: Jul 9, 2019
 *      Author: grzegorz
 */

#ifndef GUI_IMAGE_HPP_
#define GUI_IMAGE_HPP_

#include "gui.hpp"

class Image : public Widget
{
public:
	Image(std::string image) : Widget(gtk_image_new_from_file(image.c_str() ) ) {};
};

#endif /* GUI_IMAGE_HPP_ */

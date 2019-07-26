inc = -I.
inc += -Igui/

src = snake.cpp
src += gui/widget.cpp
src += gamewindow.cpp
src += gui/promptwindow.cpp
src += gameboard.cpp

all: $(src)
	g++ -o snake $(src) $(inc) `pkg-config --libs --cflags gtk+-3.0`
	./snake
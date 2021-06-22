inc = -I.
inc += -I../cpp_gui/

src = main.cpp
src += ../cpp_gui/widget.cpp
src += gamewindow.cpp
src += ../cpp_gui/promptwindow.cpp
src += gameboard.cpp
src += game.cpp
src += display.cpp
src += snake.cpp

all: $(src)
	g++ -o snake $(src) $(inc) `pkg-config --libs --cflags gtk+-3.0`
	./snake
clean:
	rm snake
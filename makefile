inc = -I.
inc += -Igui/

src = main.cpp
src += gui/widget.cpp
src += gamewindow.cpp
src += gui/promptwindow.cpp
src += gameboard.cpp
src += game.cpp
src += display.cpp
src += snake.cpp

all: $(src)
	g++ -o snake $(src) $(inc) `pkg-config --libs --cflags gtk+-3.0`
	./snake
clean:
	rm snake
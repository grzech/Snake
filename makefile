inc = -I.
inc += -I../cpp_gui/
inc += -I../cpp_gui/inc

src = main.cpp
src += ../cpp_gui/src/widget.cpp
src += gamewindow.cpp
src += ../cpp_gui/src/promptwindow.cpp
src += gameboard.cpp
src += game.cpp
src += display.cpp
src += snake.cpp
src += score.cpp
src += highscore.cpp

all: $(src)
	g++ -o snake $(src) $(inc) `pkg-config --libs --cflags gtk+-3.0`
	./snake
clean:
	rm snake
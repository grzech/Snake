GUI_LIB = ../cpp_gui/src
mkfile_path = $(abspath $(lastword $(MAKEFILE_LIST)))
current_dir = $(dir $(mkfile_path))
inc = -I$(current_dir)/inc
inc += -I$(current_dir)/../cpp_gui
inc += -I$(current_dir)/../cpp_gui/inc

src = $(wildcard $(current_dir)/src/*.cpp)
src += $(current_dir)/$(GUI_LIB)/widget.cpp
src += $(current_dir)/$(GUI_LIB)/promptwindow.cpp

tst_src = $(wildcard $(current_dir)/test/*.cpp)
files_under_test = $(current_dir)/src/score.cpp
files_under_test += $(current_dir)/src/highscore.cpp

all: $(src)
	g++ -o snake $(src) $(inc) `pkg-config --libs --cflags gtk+-3.0`
	./snake
clean:
	rm snake
unittests:
	g++ -o $(current_dir)/test/test $(tst_src) $(files_under_test) $(inc) -lgtest -lpthread
	test/test

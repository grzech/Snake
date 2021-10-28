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
gcov_flags = -fprofile-arcs -ftest-coverage
gtest_flags = -lgtest -lpthread
test_dir = $(current_dir)/test
test_target = $(test_dir)/test
coverage_dir = $(test_dir)/coverage

all: $(src)
	g++ -o $(current_dir)/snake $(src) $(inc) `pkg-config --libs --cflags gtk+-3.0`
	$(current_dir)/snake
clean:
	rm -f snake
	rm -f $(test_target)
	rm -f -r $(coverage_dir)
unittests:
	g++ -o $(test_target) $(files_under_test) $(gcov_flags) $(tst_src) $(inc) $(gtest_flags)
	$(test_target)
	gcov $(tst_src)
	mkdir $(coverage_dir)
	lcov --capture --directory . --output-file snake_test_coverage.info
	genhtml snake_test_coverage.info --output-directory $(coverage_dir)
	rm *.gcno *.gcda *.info

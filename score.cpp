#include "score.hpp"
#include <cstring>

Score::Score(std::string init_string)
{
    size_t delimeter_position = init_string.find(DELIMETER);
    name = init_string.substr(0, delimeter_position);
    delimeter_position += strlen(DELIMETER);
    points = atoi(init_string.substr(delimeter_position, init_string.length()-1).c_str());
}

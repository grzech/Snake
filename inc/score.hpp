#ifndef SCORE_HPP_
#define SCORE_HPP_

#include <string>

#define DELIMETER "\t:\t\t"

class Score
{
    public:
        Score(void) : name(""), points(0) {};
        Score(std::string name, int points) : name(name), points(points) {};
        Score(std::string init_string);
        Score(Score &base) : name(base.name), points(base.points) {};
        void update(int score_update) { points = score_update; };
        int get_score(void) { return points; };
        std::string print(void) {return std::string(name) + std::string(DELIMETER) + std::to_string(points);};
        bool operator<(Score &other) { return points < other.get_score(); };
    private:
        std::string name;
        int points;
};

#endif /* SCORE_HPP_ */

#ifndef HIGHSCORE_LIST_H_
#define HIGHSCORE_LIST_H_

#include <string>
#include "score.hpp"
#include <array>

#define SCORE_LIST_LEN 10

class HighScoreList
{
    public:
        HighScoreList(std::string path);
        ~HighScoreList();
        std::string print(bool bold=false);
        void updateScore(int score);
        void add(std::string name);
    private:
        std::string path;
        std::array<Score, SCORE_LIST_LEN+1> list;
        size_t current;
        void sort(void);
        void moveUp(void);
};

#endif /* HIGHSCORE_LIST_H_ */
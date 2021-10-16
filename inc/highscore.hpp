#ifndef HIGHSCORE_LIST_H_
#define HIGHSCORE_LIST_H_

#include <string>
#include "score.hpp"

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
        Score list[SCORE_LIST_LEN+1];
        size_t current;
        void sort(void);
        void moveUp(void);
};

#endif /* HIGHSCORE_LIST_H_ */
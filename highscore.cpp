#include "highscore.hpp"
#include <fstream>
#include <iostream>

HighScoreList::HighScoreList(std::string path) : path(path), current(SCORE_LIST_LEN)
{
    std::fstream f;
    std::string line;
    size_t i = 0;

    f.open(path, std::ios::in);
    if(f.is_open())
    {
        while(getline(f, line) && i<SCORE_LIST_LEN)
        {
            list[i++] = Score(line);
        }
        f.close();
    }
}

HighScoreList::~HighScoreList()
{
    std::fstream f;
    size_t i;

    f.open(path, std::ios::out);
    f << print();
    f.close();    
}

std::string HighScoreList::print(bool bold)
{
    std::string ret("");

    for(auto i=0U; i<=SCORE_LIST_LEN; ++i)
    {
        if(i == current && bold)
        {
            ret += "<b>" + list[i].print() + "</b>\n";    
        }
        else
        {
            ret += list[i].print() + '\n';
        }
    }

    return ret;
}

void HighScoreList::moveUp(void)
{
    Score tmp(list[current-1]);
    list[current-1] = list[current];
    list[current] = tmp;
}

void HighScoreList::sort(void)
{
    for(; current>0; --current)
    {
        if(list[current-1] < list[current])
        {
            moveUp();
        }
        else
        {
            break;
        }
    }
}

void HighScoreList::updateScore(int score)
{
    list[current].update(score);
    sort();
}

void HighScoreList::add(std::string name)
{
    current = SCORE_LIST_LEN;
    list[current] = Score(name, 0);
}

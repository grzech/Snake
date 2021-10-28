#include <gtest/gtest.h>
#include "score.hpp"
#include "highscore.hpp"
#include <fstream>
#include <string>
#include <cstdio>
#include <iostream>
#include <array>

TEST(SCORE, creating_score_instance_from_void)
{
    std::string expected_string = "" DELIMETER "0";
    Score s;
    ASSERT_EQ(s.print(), expected_string);
}

TEST(SCORE, creating_score_instance_from_name_and_points)
{
    std::string name("Test Name");
    int points = 197;
    std::string expected_string = name + DELIMETER + std::to_string(points);
    Score s(name, points);
    ASSERT_EQ(s.print(), expected_string);
}

TEST(SCORE, creating_score_instance_from_init_string)
{
    std::string init_string("Name" DELIMETER "1097");
    Score s(init_string);
    ASSERT_EQ(s.print(), init_string);
}

TEST(SCORE, creating_instance_from_another_instance)
{
    Score first("ADAM", 100);
    Score second(first);

    ASSERT_EQ(first.print(), second.print());
}

TEST(SCORE, get_score_should_return_score)
{
    std::string name("Test Name");
    int points = 394;
    Score s(name, points);
    ASSERT_EQ(s.get_score(), points);
}

TEST(SCORE, update_score_should_introduce_new_score_value)
{
    std::string name("Test Name");
    int points = 394;
    Score s(name, points);
    ASSERT_EQ(s.get_score(), points);
    points = 101;
    s.update(points);
    ASSERT_EQ(s.get_score(), points);
    ASSERT_EQ(s.print(), name + DELIMETER + std::to_string(points));
}

TEST(SCORE, comparison_should_return_true_if_another_one_is_greater)
{
    Score first("EVE", 1);
    Score second("EVE", 2);

    ASSERT_TRUE(first < second);
}

TEST(SCORE, comparison_should_return_false_if_another_one_is_equal)
{
    Score first("EVE", 1);
    Score second("ABEL", 1);

    ASSERT_FALSE(first < second);
}

TEST(SCORE, comparison_should_return_false_if_another_one_is_smaller)
{
    Score first("EVE", 1);
    Score second("ABEL", 0);

    ASSERT_FALSE(first < second);
}

TEST(HIGHSCORE, constructor_should_load_data_from_file)
{
    std::string f_name("test_file.txt");
    std::string expected_string ( "AAA" DELIMETER "10\n" \
                                  "BBB" DELIMETER "9\n" \
                                  "CCC" DELIMETER "8\n" \
                                  "DDD" DELIMETER "7\n" \
                                  "EEE" DELIMETER "6\n" \
                                  "FFF" DELIMETER "5\n" \
                                  "GGG" DELIMETER "4\n" \
                                  "HHH" DELIMETER "3\n" \
                                  "III" DELIMETER "2\n" \
                                  "JJJ" DELIMETER "1\n");
    std::fstream f;
    f.open(f_name, std::ios::out);
    f << expected_string;
    f.close();

    HighScoreList *lst = new HighScoreList(f_name);
    ASSERT_EQ(lst->print(), expected_string);
    delete lst;
    std::remove(f_name.c_str());
}

TEST(HIGHSCORE, when_file_doesnt_exist_list_should_be_filled_with_defaults)
{
    std::string f_name("non_existing_file.txt");
    std::string expected_string ( "" DELIMETER "0\n" \
                                  "" DELIMETER "0\n" \
                                  "" DELIMETER "0\n" \
                                  "" DELIMETER "0\n" \
                                  "" DELIMETER "0\n" \
                                  "" DELIMETER "0\n" \
                                  "" DELIMETER "0\n" \
                                  "" DELIMETER "0\n" \
                                  "" DELIMETER "0\n" \
                                  "" DELIMETER "0\n");
    
    HighScoreList *lst = new HighScoreList(f_name);
    ASSERT_EQ(lst->print(), expected_string);
    delete lst;
    std::remove(f_name.c_str());
}

TEST(HIGHSCORE, destructor_should_write_data_to_file)
{
    std::string path("non_existing_file.txt");
    HighScoreList *hs = new HighScoreList(path);
    delete hs;
    std::fstream f;
    std::string line;
    Score empty_score;
    f.open(path, std::ios::in);
    ASSERT_TRUE(f.is_open());
    if(f.is_open())
    {
        while(getline(f, line))
        {
            ASSERT_EQ(line, empty_score.print());
        }
        f.close();
    }
    std::remove(path.c_str());
}

TEST(HIGHSCORE, new_result_should_be_put_to_list)
{
    std::string f_name("new_file.txt");
    HighScoreList *lst = new HighScoreList(f_name);
    std::string name("Test Name");
    int score = 100;
    lst->add(name);
    lst->updateScore(score);
    ASSERT_TRUE(lst->print().find(name + DELIMETER + std::to_string(score)) != std::string::npos);
    delete lst;
    std::remove(f_name.c_str());
}

TEST(HIGHSCORE, new_score_should_be_moved_up_when_is_bigger_than_others)
{
    std::string f_name("test_file.txt");
    std::fstream f;
    
    f.open(f_name, std::ios::out);
    f <<    "AAA" DELIMETER "10\n" \
            "BBB" DELIMETER "8\n" \
            "CCC" DELIMETER "8\n" \
            "DDD" DELIMETER "8\n" \
            "EEE" DELIMETER "8\n" \
            "FFF" DELIMETER "5\n" \
            "GGG" DELIMETER "3\n" \
            "HHH" DELIMETER "3\n" \
            "III" DELIMETER "2\n" \
            "JJJ" DELIMETER "1\n";
    f.close();

    HighScoreList *lst = new HighScoreList(f_name);
    lst->add("Test Name");
    ASSERT_EQ(lst->print(), "AAA" DELIMETER "10\n" \
                            "BBB" DELIMETER "8\n" \
                            "CCC" DELIMETER "8\n" \
                            "DDD" DELIMETER "8\n" \
                            "EEE" DELIMETER "8\n" \
                            "FFF" DELIMETER "5\n" \
                            "GGG" DELIMETER "3\n" \
                            "HHH" DELIMETER "3\n" \
                            "III" DELIMETER "2\n" \
                            "JJJ" DELIMETER "1\n");
    lst->updateScore(2);
    ASSERT_EQ(lst->print(), "AAA" DELIMETER "10\n" \
                            "BBB" DELIMETER "8\n" \
                            "CCC" DELIMETER "8\n" \
                            "DDD" DELIMETER "8\n" \
                            "EEE" DELIMETER "8\n" \
                            "FFF" DELIMETER "5\n" \
                            "GGG" DELIMETER "3\n" \
                            "HHH" DELIMETER "3\n" \
                            "III" DELIMETER "2\n" \
                            "Test Name" DELIMETER "2\n");
    lst->updateScore(4);
    ASSERT_EQ(lst->print(), "AAA" DELIMETER "10\n" \
                            "BBB" DELIMETER "8\n" \
                            "CCC" DELIMETER "8\n" \
                            "DDD" DELIMETER "8\n" \
                            "EEE" DELIMETER "8\n" \
                            "FFF" DELIMETER "5\n" \
                            "Test Name" DELIMETER "4\n" \
                            "GGG" DELIMETER "3\n" \
                            "HHH" DELIMETER "3\n" \
                            "III" DELIMETER "2\n" \
                            );
    lst->updateScore(8);
    ASSERT_EQ(lst->print(), "AAA" DELIMETER "10\n" \
                            "BBB" DELIMETER "8\n" \
                            "CCC" DELIMETER "8\n" \
                            "DDD" DELIMETER "8\n" \
                            "EEE" DELIMETER "8\n" \
                            "Test Name" DELIMETER "8\n" \
                            "FFF" DELIMETER "5\n" \
                            "GGG" DELIMETER "3\n" \
                            "HHH" DELIMETER "3\n" \
                            "III" DELIMETER "2\n" \
                            );
    lst->updateScore(11);
    ASSERT_EQ(lst->print(), "Test Name" DELIMETER "11\n" \
                            "AAA" DELIMETER "10\n" \
                            "BBB" DELIMETER "8\n" \
                            "CCC" DELIMETER "8\n" \
                            "DDD" DELIMETER "8\n" \
                            "EEE" DELIMETER "8\n" \
                            "FFF" DELIMETER "5\n" \
                            "GGG" DELIMETER "3\n" \
                            "HHH" DELIMETER "3\n" \
                            "III" DELIMETER "2\n" \
                            );
    delete lst;
    std::remove(f_name.c_str());
}

TEST(HIGHSCORE, using_add_multiple_times_adds_multiple_new_inputs_on_list)
{
    std::string f_name("non_existing_file.txt");
    
    HighScoreList *lst = new HighScoreList(f_name);
    ASSERT_EQ(lst->print(), "" DELIMETER "0\n" \
                            "" DELIMETER "0\n" \
                            "" DELIMETER "0\n" \
                            "" DELIMETER "0\n" \
                            "" DELIMETER "0\n" \
                            "" DELIMETER "0\n" \
                            "" DELIMETER "0\n" \
                            "" DELIMETER "0\n" \
                            "" DELIMETER "0\n" \
                            "" DELIMETER "0\n");
    lst->add("first");
    lst->updateScore(1);
    lst->add("second");
    lst->updateScore(10);
    lst->add("third");
    lst->updateScore(3);
    lst->add("fourth");
    lst->updateScore(3);
    lst->add("fifth");
    lst->updateScore(1001);
    lst->add("sixth");
    lst->updateScore(2011);
    lst->add("seventh");
    lst->updateScore(1);
    lst->add("eighth");
    lst->updateScore(1001);
    lst->add("ninth");
    lst->updateScore(10798);
    lst->add("tenth");
    lst->updateScore(3000);
    lst->add("eleventh");
    lst->updateScore(1);
    lst->add("twelveth");
    lst->updateScore(33790);
    std::string expected_string("twelveth" DELIMETER "33790\n" \
                                "ninth" DELIMETER "10798\n" \
                                "tenth" DELIMETER "3000\n" \
                                "sixth" DELIMETER "2011\n" \
                                "fifth" DELIMETER "1001\n" \
                                "eighth" DELIMETER "1001\n" \
                                "second" DELIMETER "10\n" \
                                "third" DELIMETER "3\n" \
                                "fourth" DELIMETER "3\n" \
                                "first" DELIMETER "1\n");
    ASSERT_EQ(lst->print(), expected_string);
    delete lst;
    std::fstream f;
    std::string line;
    std::string file_content;
    f.open(f_name, std::ios::in);
    ASSERT_TRUE(f.is_open());
    if(f.is_open())
    {
        while(getline(f, line))
        {
            file_content += line + "\n";
        }
        f.close();
    }
    ASSERT_EQ(file_content, expected_string);
    std::remove(f_name.c_str());
}

TEST(HIGHSCORE, when_bool_flag_is_true_then_current_score_should_be_bolded)
{
    std::string f_name("test_file.txt");
    std::fstream f;
    
    f.open(f_name, std::ios::out);
    f <<    "AAA" DELIMETER "10\n" \
            "BBB" DELIMETER "8\n" \
            "CCC" DELIMETER "8\n" \
            "DDD" DELIMETER "8\n" \
            "EEE" DELIMETER "8\n" \
            "FFF" DELIMETER "5\n" \
            "GGG" DELIMETER "3\n" \
            "HHH" DELIMETER "3\n" \
            "III" DELIMETER "2\n" \
            "JJJ" DELIMETER "1\n";
    f.close();

    HighScoreList *lst = new HighScoreList(f_name);
    lst->add("Test");
    lst->updateScore(7);

    ASSERT_EQ(lst->print(), "AAA" DELIMETER "10\n" \
                            "BBB" DELIMETER "8\n" \
                            "CCC" DELIMETER "8\n" \
                            "DDD" DELIMETER "8\n" \
                            "EEE" DELIMETER "8\n" \
                            "Test" DELIMETER "7\n" \
                            "FFF" DELIMETER "5\n" \
                            "GGG" DELIMETER "3\n" \
                            "HHH" DELIMETER "3\n" \
                            "III" DELIMETER "2\n");

    ASSERT_EQ(lst->print(true), "AAA" DELIMETER "10\n" \
                            "BBB" DELIMETER "8\n" \
                            "CCC" DELIMETER "8\n" \
                            "DDD" DELIMETER "8\n" \
                            "EEE" DELIMETER "8\n" \
                            "<b>Test" DELIMETER "7</b>\n" \
                            "FFF" DELIMETER "5\n" \
                            "GGG" DELIMETER "3\n" \
                            "HHH" DELIMETER "3\n" \
                            "III" DELIMETER "2\n");

    delete lst;
    std::remove(f_name.c_str());
}

int main(int argc, char *argv[]) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

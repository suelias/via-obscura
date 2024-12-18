//----------------------LIBRARYS---------------------------------------

#include <stdio.h>
#include <ncurses.h>                            //used for interface interaction and input
                                                //include interface of main-functions
#include <stdlib.h>                             // standard C-bib
#include <signal.h>
#include <string.h>                             //manupulation of chars and strings

#include <unistd.h>
#include "unity/unity.h"

#include "header_files/main.h"

void setUp(void){}
void tearDown(void){}

void test_get_level_path(void)
{
    char levelName[20];
    char highscorepath[20];

    get_level_path(1,levelName,highscorepath);
    TEST_ASSERT_EQUAL_STRING(LEVEL_1_PATH,levelName);
    TEST_ASSERT_EQUAL_STRING(HIGHSCORE_1_PATH,highscorepath);

    get_level_path(2,levelName,highscorepath);
    TEST_ASSERT_EQUAL_STRING(LEVEL_2_PATH,levelName);
    TEST_ASSERT_EQUAL_STRING(HIGHSCORE_2_PATH,highscorepath);

    get_level_path(3,levelName,highscorepath);
    TEST_ASSERT_EQUAL_STRING(LEVEL_3_PATH,levelName);
    TEST_ASSERT_EQUAL_STRING(HIGHSCORE_3_PATH,highscorepath);
}

void test_key_check(void)
{
    keyCount = 1;
    char c = ' ';
    key_check(&c);
    TEST_ASSERT_EQUAL_INT(1, keyCount);

    c= KEY_CHAR;
    key_check(&c);
    TEST_ASSERT_EQUAL_INT(0, keyCount);
}

void test_game_won_check(void)
{
    keyCount = 1;
    char c = ' ';
    game_won_check(&c);
    TEST_ASSERT_EQUAL_INT(false,gameWon);

    keyCount = 1;
    c = FINISH_CHAR;
    game_won_check(&c);
    TEST_ASSERT_EQUAL_INT(false,gameWon);

    keyCount = 0;
    c = ' ';
    game_won_check(&c);
    TEST_ASSERT_EQUAL_INT(false,gameWon);

    keyCount = 0;
    c = FINISH_CHAR;
    game_won_check(&c);
    TEST_ASSERT_EQUAL_INT(true,gameWon);
}

void test_handle_input(void) // tests if player coordinates gets updated correctly
{
    Player player = {5,5,'@',COLOR_GREEN};

    handle_input(&player, KEY_DOWN);
    TEST_ASSERT_EQUAL_INT(5,player.x);
    TEST_ASSERT_EQUAL_INT(6,player.y);

    handle_input(&player, KEY_LEFT);
    TEST_ASSERT_EQUAL_INT(4,player.x);
    TEST_ASSERT_EQUAL_INT(6,player.y);

    handle_input(&player, KEY_RIGHT);
    TEST_ASSERT_EQUAL_INT(5,player.x);
    TEST_ASSERT_EQUAL_INT(6,player.y);

    handle_input(&player, KEY_UP);
    TEST_ASSERT_EQUAL_INT(5,player.x);
    TEST_ASSERT_EQUAL_INT(5,player.y);
}

void test_update_start_screen(void)
{
    int levelCount = 3;
    int keyInput = KEY_DOWN;
    int selectedLevel = update_start_screen(keyInput, levelCount);
    TEST_ASSERT_EQUAL_INT(2, selectedLevel);

    keyInput = KEY_DOWN;
    selectedLevel = update_start_screen(keyInput, levelCount);
    TEST_ASSERT_EQUAL_INT(3, selectedLevel);

    keyInput = KEY_DOWN;
    selectedLevel = update_start_screen(keyInput, levelCount);
    TEST_ASSERT_EQUAL_INT(1, selectedLevel);

    keyInput = KEY_UP;
    selectedLevel = update_start_screen(keyInput, levelCount);
    TEST_ASSERT_EQUAL_INT(3, selectedLevel);
}

void test_is_border_hit(void)
{
    char c = BORDER_CHAR;
    bool returnvalue =  is_border_hit(&c);
    TEST_ASSERT_EQUAL_INT(true, returnvalue);

    c = KEY_CHAR;
    returnvalue =  is_border_hit(&c);
    TEST_ASSERT_EQUAL_INT(false, returnvalue);
}


int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_get_level_path);
    RUN_TEST(test_handle_input);
    RUN_TEST(test_key_check);
    RUN_TEST(test_game_won_check);
    RUN_TEST(test_update_start_screen);
    RUN_TEST(test_is_border_hit);
    return UNITY_END();
}
//----------------------LIBRARYS---------------------------------------

#include <stdio.h>
#include <ncurses.h>                            //used for interface interaction and input
                                                //include interface of main-functions
#include <stdlib.h>                             // standard C-bib
#include <signal.h>
#include <string.h>                             //manupulation of chars and strings

#include <unistd.h>     
                   //sleep for elias thanks nur vorrübergehend!
#include "unity/unity.h"

#include "header_files/main.h"

void setUp(void){}
void tearDown(void){}

void test_get_level_path(void)
{
    char levelName[20];
    get_level_path(0,levelName);
    TEST_ASSERT_EQUAL_STRING("lev1.txt",levelName); // tests if y1 equals correct txt-input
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


int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_get_level_path);
    RUN_TEST(test_handle_input);
    return UNITY_END();
}
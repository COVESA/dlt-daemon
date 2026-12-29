#include <stdio.h>
#include <gtest/gtest.h>
#include <limits.h>
#include <syslog.h>

extern "C" {
#include "dlt-control-common.h"
#include "dlt-daemon.h"
}

#define PWD_LEN 100
#define BINARY_FILE_NAME "/testfile_extended.dlt"
#define JSON_FILTER_NAME "/tesfilter.json"
/* Begin Method: dlt_common::dlt_message_print_ascii with json filter*/
TEST(t_dlt_message_print_ascii_with_json_filter, normal)
{
    DltFile file;
    DltFilter filter;
    static char text[DLT_DAEMON_TEXTSIZE];

    /* Get PWD so file can be used*/
    char pwd[PWD_LEN];
    char openfile[PWD_LEN -1 + sizeof(BINARY_FILE_NAME)];

    /* ignore returned value from getcwd */
    if (getcwd(pwd, PWD_LEN) == NULL) { }

    char openfilter[PWD_LEN + sizeof(JSON_FILTER_NAME)];
    sprintf(openfile, "%s" BINARY_FILE_NAME, pwd);
    sprintf(openfilter, "%s" JSON_FILTER_NAME, pwd);
    /*---------------------------------------*/

    /* Normal Use-Case, expect 0 */
    EXPECT_LE(DLT_RETURN_OK, dlt_file_init(&file, 0));
    EXPECT_LE(DLT_RETURN_OK, dlt_filter_init(&filter, 0));
    EXPECT_LE(DLT_RETURN_OK, dlt_json_filter_load(&filter, openfilter, 0));
    EXPECT_LE(DLT_RETURN_OK, dlt_file_set_filter(&file, &filter, 0));
    EXPECT_LE(DLT_RETURN_OK, dlt_file_open(&file, openfile, 0));

    char tmp[DLT_ID_SIZE + 1];
    strncpy(tmp, filter.apid[0], DLT_ID_SIZE);
    tmp[DLT_ID_SIZE] = '\0';
    EXPECT_STREQ("LOG", tmp);
    EXPECT_EQ(3, filter.log_level[0]);
    EXPECT_EQ(0, filter.payload_min[0]);
    EXPECT_EQ(INT32_MAX, filter.payload_max[0]);


    strncpy(tmp, filter.apid[1], DLT_ID_SIZE);
    EXPECT_STREQ("app", tmp);
    strncpy(tmp, filter.ctid[1], DLT_ID_SIZE);
    EXPECT_STREQ("", tmp);

    EXPECT_EQ(0, filter.log_level[2]);
    EXPECT_EQ(20, filter.payload_min[2]);
    EXPECT_EQ(50, filter.payload_max[2]);

    while (dlt_file_read(&file, 0) >= 0) { }

    for (int i = 0; i < file.counter; i++) {
        EXPECT_LE(DLT_RETURN_OK, dlt_file_message(&file, i, 0));
        EXPECT_LE(DLT_RETURN_OK, dlt_message_print_ascii(&file.msg, text, DLT_DAEMON_TEXTSIZE, 0));
    }

    for (int i = 0; i < file.counter; i++) {
        EXPECT_LE(DLT_RETURN_OK, dlt_file_message(&file, i, 0));
        EXPECT_LE(DLT_RETURN_OK, dlt_message_print_ascii(&file.msg, text, DLT_DAEMON_TEXTSIZE, 1));
    }

    EXPECT_LE(DLT_RETURN_OK, dlt_file_free(&file, 0));
}
/* Begin Method: dlt_common::dlt_message_print_ascii with json filter*/
TEST(t_dlt_message_print_ascii_with_json_filter_v2, normal)
{
    DltFile file;
    DltFilter filter;
    static char text[DLT_DAEMON_TEXTSIZE];

    /* Get PWD so file can be used*/
    char pwd[PWD_LEN];
    char openfile[PWD_LEN  + sizeof(BINARY_FILE_NAME)];

    /* ignore returned value from getcwd */
    if (getcwd(pwd, PWD_LEN) == NULL) { }

    char openfilter[PWD_LEN + sizeof(JSON_FILTER_NAME)];
    sprintf(openfile, "%s" BINARY_FILE_NAME, pwd);
    sprintf(openfilter, "%s" JSON_FILTER_NAME, pwd);
    /*---------------------------------------*/

    /* Normal Use-Case, expect 0 */
    EXPECT_LE(DLT_RETURN_OK, dlt_file_init_v2(&file, 0));
    EXPECT_LE(DLT_RETURN_OK, dlt_filter_init_v2(&filter, 0));
    EXPECT_LE(DLT_RETURN_OK, dlt_json_filter_load_v2(&filter, openfilter, 0));
    EXPECT_LE(DLT_RETURN_OK, dlt_file_set_filter_v2(&file, &filter, 0));
    EXPECT_LE(DLT_RETURN_OK, dlt_file_open_v2(&file, openfile, 0));

    char tmp[DLT_ID_SIZE + 1];
    strncpy(tmp, filter.apid[0], DLT_ID_SIZE);
    tmp[DLT_ID_SIZE] = {};
    EXPECT_STREQ("LOG", tmp);
    EXPECT_EQ(3, filter.log_level[0]);
    EXPECT_EQ(0, filter.payload_min[0]);
    EXPECT_EQ(INT32_MAX, filter.payload_max[0]);


    strncpy(tmp, filter.apid[1], DLT_ID_SIZE);
    EXPECT_STREQ("app", tmp);
    strncpy(tmp, filter.ctid[1], DLT_ID_SIZE);
    EXPECT_STREQ("", tmp);

    EXPECT_EQ(0, filter.log_level[2]);
    EXPECT_EQ(20, filter.payload_min[2]);
    EXPECT_EQ(50, filter.payload_max[2]);

    while (dlt_file_read(&file, 0) >= 0) { }

    for (int i = 0; i < file.counter; i++) {
        EXPECT_LE(DLT_RETURN_OK, dlt_file_message(&file, i, 0));
        EXPECT_LE(DLT_RETURN_OK, dlt_message_print_ascii_v2(&file.msgv2, text, DLT_DAEMON_TEXTSIZE, 0));
    }

    for (int i = 0; i < file.counter; i++) {
        EXPECT_LE(DLT_RETURN_OK, dlt_file_message(&file, i, 0));
        EXPECT_LE(DLT_RETURN_OK, dlt_message_print_ascii_v2(&file.msgv2, text, DLT_DAEMON_TEXTSIZE, 1));
    }

    EXPECT_LE(DLT_RETURN_OK, dlt_file_free_v2(&file, 0));
}
TEST(t_dlt_message_print_ascii_with_json_filter, abnormal)
{
    /* equal with t_dlt_message_print_ascii */
}
TEST(t_dlt_message_print_ascii_with_json_filter, nullpointer)
{
    /* equal with t_dlt_message_print_ascii */
}
/* End Method: dlt_common::dlt_message_print_ascii with json filter*/

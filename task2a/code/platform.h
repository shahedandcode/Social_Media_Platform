#ifndef PLATFORM_H
#define PLATFORM_H

#include "post.h"
#include <stdbool.h>

typedef struct Platform {
    Post* posthead;
    Post* lastviewedPost;
    int postcount;
} Platform;

Platform* create_platform();

bool add_post(const char* username, const char* caption);

bool delete_post(int n);

Post* view_post(int n);

Post* curr_post();

Post* prev_post();

Post* next_post();

bool add_comment(const char* username, const char* content);

bool delete_comment(int n);

Comment* view_comments();

bool add_reply(const char* username, const char* content, int n);

bool delete_reply(int n, int m);

#endif
#ifndef POST_H
#define POST_H

#include "comment.h"

typedef struct Post {
  char username[100];
  char caption[400];
  Comment* commenthead;
  int commentcount;
  struct Post* next;
} Post;

Post* create_post(const char* username, const char* caption);
void free_post(Post* post);
#endif
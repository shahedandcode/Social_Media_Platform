#ifndef COMMENT_H
#define COMMENT_H

#include "reply.h"

typedef struct Comment{
  char username[100];
  char content[400];
  Reply* replyhead;
  int replycount;
  struct Comment* next;
} Comment;

Comment* create_comment (const char* username, const char* content);
void free_comment (Comment* comment);
#endif
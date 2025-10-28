#ifndef REPLY_H
#define REPLY_H

typedef struct Reply{
  char username[100];
  char content[400];
  struct Reply* next;
} Reply ;

Reply* create_reply(const char* username, const char* content);
void free_reply(Reply* reply);
#endif
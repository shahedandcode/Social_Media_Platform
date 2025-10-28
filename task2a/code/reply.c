#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "reply.h"

Reply* create_reply (const char* username, const char* content){
    Reply* newreply = (Reply*) malloc(sizeof(Reply));
    if (!newreply){
        printf("Aloocation failed.\n");
        return NULL;
    }
    strcpy(newreply->username, username);  
    strcpy(newreply->content, content);
    newreply->next = NULL;
    return newreply;
}

void free_reply(Reply* reply) {
    if (!reply) return;
    free(reply);
}
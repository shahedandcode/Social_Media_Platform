#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "comment.h"

Comment* create_comment(const char* username, const char* content){
    Comment* newComment= (Comment*)malloc(sizeof(Comment));
    if(!newComment){
        printf("Aloocation failed.\n");
        return NULL;
    } 
    strcpy(newComment->username, username);
    strcpy(newComment->content, content);
    newComment->replyhead = NULL;
    newComment->next = NULL;
    newComment->replycount = 0;
    return newComment;
}

void free_comment(Comment* comment) {
    if (!comment) return;
    Reply* curr= comment->replyhead;
    while(curr){
        Reply* temp = curr->next;
        free_reply(curr);
        curr = temp;
    }
    free(comment);
}

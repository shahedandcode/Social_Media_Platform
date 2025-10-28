#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "post.h"

Post* create_post(const char* username, const char* caption){
    Post* newPost = (Post*)malloc(sizeof(Post));
    if(!newPost){
        printf("Allocation failed.\n");
        return NULL;
    }
    strcpy(newPost->username, username);
    strcpy(newPost->caption, caption);
    newPost->commenthead= NULL;
    newPost->next= NULL;
    newPost->commentcount =0;
    return newPost;
}

void free_post( Post* post){
    if(!post) return;
    Comment* curr= post->commenthead;
    while(curr){
        Comment* temp= curr->next;
        free_comment(curr);
        curr = temp;
    }
    free(post);
}
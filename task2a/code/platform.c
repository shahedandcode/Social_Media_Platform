#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "platform.h"

static Platform* originalplatform= NULL;

Platform* create_platform(){
    if (originalplatform) {
        printf("Already created.\n");
        return originalplatform;
    }
    originalplatform = (Platform*)malloc(sizeof(Platform));
    if(!originalplatform) {
        printf("Allocation failed.\n");
        return NULL;
    }
    originalplatform->posthead = NULL;
    originalplatform->postcount = 0;
    originalplatform->lastviewedPost= NULL;

    return originalplatform;
}


bool add_post(const char* username, const char* caption){
    if(!originalplatform) return false;
    Post* newPost = create_post(username, caption);
    if (!newPost) return false;

    if (!originalplatform->posthead) {
        originalplatform->posthead= newPost;
    } 
    else{
        Post* curr= originalplatform->posthead;
        while(curr->next) curr= curr->next;
        curr->next = newPost;
    }
    originalplatform->postcount++; 
    return true;
} 

bool delete_post(int n){
    if(!originalplatform || n<1 || n > originalplatform->postcount) return false;
    int idx= originalplatform->postcount - n;

    Post* prev= NULL;
    Post* curr= originalplatform->posthead;
    for(int i=0; i<idx; i++){
        prev= curr;
        curr= curr->next;
    }
    if(!curr) return false;

    if(prev) prev->next = curr->next;
    else originalplatform->posthead = curr->next;

    free_post(curr);
    originalplatform->postcount--;
    return true;
}

Post* view_post(int n){
    if(!originalplatform || n<1 || n > originalplatform->postcount) return NULL;
    int idx= originalplatform->postcount - n;
    Post* curr= originalplatform->posthead;
    for(int i=0; i<idx; i++){
        curr= curr->next;
    }
    originalplatform->lastviewedPost= curr;
    return curr;
}

Post* curr_post(){
    if(!originalplatform) return NULL;
    if(originalplatform->lastviewedPost) return originalplatform->lastviewedPost;
    return NULL;
}

Post* prev_post(){
    if(!originalplatform || !originalplatform->lastviewedPost || originalplatform->postcount==0) return NULL;
    Post* curr= originalplatform->lastviewedPost;
    if(curr->next){
        originalplatform->lastviewedPost = curr->next;
        return curr->next;
    }
    return curr;
}

Post* next_post(){
    if(!originalplatform  || originalplatform->postcount==0 || !originalplatform->lastviewedPost) return NULL;
    Post* curr = originalplatform->posthead;
    if(curr == originalplatform->lastviewedPost) return curr;
    while(curr->next && curr->next!= originalplatform->lastviewedPost) curr = curr->next;
    if(!curr->next) return NULL;
    originalplatform->lastviewedPost = curr;
    return curr;
}

bool add_comment(const char* username, const char* content){
    if(!originalplatform || !originalplatform->lastviewedPost) return false;
    Comment* newcomment = create_comment(username, content);
    if(!newcomment) return false;

    if(!originalplatform->lastviewedPost->commenthead) 
    originalplatform->lastviewedPost->commenthead = newcomment;
    else{
        Comment* curr = originalplatform->lastviewedPost->commenthead;
        while(curr->next) curr = curr->next;
        curr->next = newcomment;
    }
    originalplatform->lastviewedPost->commentcount++;
    return true;
}

bool delete_comment(int n){
    if(!originalplatform || !originalplatform->lastviewedPost || n<1 || n > originalplatform->lastviewedPost->commentcount) return false;
    Post* post = originalplatform->lastviewedPost;
    int idx = post->commentcount - n;

    Comment* prev = NULL;
    Comment* curr = post->commenthead;
    for(int i=0; i<idx; i++){
        prev= curr;
        curr= curr->next;
    }
    if(!curr) return false;
    if(prev) prev->next = curr->next;
    else post->commenthead = curr->next;
    free_comment(curr);
    post->commentcount--;
    return true;
}

Comment* view_comments(){
    if(!originalplatform || !originalplatform->lastviewedPost) return NULL;
    return originalplatform->lastviewedPost->commenthead;
}

bool add_reply(const char* username, const char* content, int n){
    if(!originalplatform || !originalplatform->lastviewedPost) return false;
    Post* post = originalplatform->lastviewedPost;
    if(n<1 || n>post->commentcount) return false;
    int idx = post->commentcount - n;
    Comment* curr= post->commenthead;
    for(int i=0; i<idx; i++){
        curr = curr->next;
    }
    Reply* newreply = create_reply(username, content);
    if(!newreply) return false;
    if(!curr->replyhead) curr->replyhead = newreply;
    else{
        Reply* temp = curr->replyhead;
        while(temp->next) temp = temp->next;
        temp->next = newreply;
    }
    curr->replycount++;
    return true;
}

bool delete_reply(int n, int m){
    if(!originalplatform || !originalplatform->lastviewedPost || n<1 || m<1 || n > originalplatform->lastviewedPost->commentcount) return false;
    Post* post = originalplatform->lastviewedPost;
    int idx = post->commentcount - n;

    Comment* com = post->commenthead;
    for(int i=0; i<idx; i++) com = com->next;

    if(m > com->replycount) return false;
    idx = com->replycount - m;

    Reply* prev = NULL;
    Reply* curr = com->replyhead;
    for(int i=0; i<idx; i++){
        prev = curr;
        curr = curr->next;
    }
    if(!curr) return false;
    if(prev) prev->next = curr->next;
    else com->replyhead = curr->next;
    free_reply(curr);
    com->replycount--;
    return true;
}

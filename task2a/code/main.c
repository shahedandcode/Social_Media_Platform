#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "platform.h"
#define limit 25
#define unlim 100
#define contlim 400

void print_post(Post* post){
    if(!post){
        printf("No post to be displayed.\n");
        return;
    }
    printf("[%s]: %s\n", post->username, post->caption);
}
void print_comments(Comment* head){
    Comment* curr= head;
    while(curr){
        printf("%s: %s\n", curr->username, curr->content);
        Reply* ptr= curr->replyhead;
        while(ptr){
            printf("->%s: %s\n", ptr->username, ptr->content);
            ptr= ptr->next;
        }
        curr= curr->next;
    }
}


int main() {
    Platform *platform = NULL;
    char inp[limit];
    printf("Welcome\n");
    printf("Here is the MENU of operations you can perform:\n");
    printf("create_platform\nadd_post\ndelete_post\nview_post\ncurrent_post\nprevious_post\nnext_post\nadd_comment\ndelete_comment\nview_comments\nadd_reply\ndelete_reply.\n");
    printf("NOTE: Commands are case sensitive and do create platform before accessing anyother operation.\n\n");

    while(true){
        printf("Enter the command:\n");
        fgets(inp, sizeof(inp), stdin);
        inp[strcspn(inp, "\n")] = 0;
        
        if(strcmp(inp, "create_platform") == 0){
            platform = create_platform();
            if (platform) printf("Platform created\n");
            else printf("Platform couldn't be created\n");
        }

        else if(strcmp(inp, "add_post")==0){
            char username[unlim], caption[contlim];
            printf("Enter the username: \n");
            scanf("%s", username);
            while(getchar() != '\n');
            printf("Enter the caption: \n");
            fgets(caption, sizeof(caption), stdin);
            caption[strcspn(caption, "\n")] = 0;

            if(add_post(username, caption)) printf("Post added.\n");
            else printf("Post couldn't be added.\n");
        }

        else if(strcmp(inp, "delete_post")==0){
            int n;
            printf("Enter the post number to be deleted:\n");
            scanf("%d", &n);
            while(getchar() != '\n');

            if(delete_post(n)) printf("Post deleted. \n");
            else printf("Post couldn't be deleted. \n");
        }

        else if(strcmp(inp, "view_post")==0){
            int n;
            printf("Enter the post number to be viewed:\n");
            scanf("%d", &n);
            while(getchar() != '\n');

            Post* post= view_post(n);
            if(!post) printf("Post doesn't exist.\n");
            else print_post(post);
        }

        else if(strcmp(inp, "current_post")==0){
            Post* post= curr_post();
            if(!post) printf("Current Post doesn't exit. \n");
            else print_post(post);
        }

        else if(strcmp(inp, "previous_post")==0){
            Post* post= prev_post();
            if(!post) printf("Previous Post doesn't exit. \n");
            else print_post(post);
        }

        else if(strcmp(inp, "next_post")==0){
            Post* post= next_post();
            if(!post) printf("Next Post doesn't exit. \n");
            else print_post(post);
        }

        else if(strcmp(inp, "add_comment")==0){
            char username[unlim], content[contlim];
            printf("Enter the username: \n");
            scanf("%s", username);
            while(getchar() != '\n');
            printf("Enter the content: \n");
            fgets(content, sizeof(content), stdin);
            content[strcspn(content, "\n")] = 0;
            if(add_comment(username, content)) printf("Comment added.\n");
            else printf("Comment couldn't be added.\n");
        }

        else if(strcmp(inp, "delete_comment")==0){
            int n;
            printf("Enter the comment number to be deleted:\n");
            scanf("%d", &n);
            while(getchar() != '\n');

            if(delete_comment(n)) printf("Comment deleted. \n");
            else printf("Comment couldn't be deleted. \n");
        }

        else if(strcmp(inp, "view_comments")==0){
            Comment* comments = view_comments();
            if(comments) print_comments(comments);
            else printf("No comments.\n");
        }

        else if(strcmp(inp, "add_reply")==0){
            char username[unlim], content[contlim];
            printf("Enter the username: \n");
            scanf("%s", username);
            while(getchar() != '\n');
            printf("Enter the content: \n");
            fgets(content, sizeof(content), stdin);
            content[strcspn(content, "\n")] = 0;

            printf("Enter the comment number to reply to:\n");
            int n;
            scanf("%d", &n);
            while(getchar() != '\n');
            if(add_reply(username, content, n)) printf("Reply added.\n");
            else printf("Reply addition failed.\n"); 
        }

        else if(strcmp(inp, "delete_reply")==0){
            int n, m;
            printf("Enter comment number:\n");
            scanf("%d", &n);
            while(getchar() != '\n');
            printf("Enter reply number to be deleted:\n");
            scanf("%d", &m);
            while(getchar() != '\n');
            if (delete_reply(n, m)) printf("Reply deleted.\n");
            else printf("Reply deletion failed. \n");
        }

        else if(strcmp(inp, "exit")==0){
            free(platform);
            printf("Exiting the platform.\n");
            printf("Thank You.");
            break;
        }

        else {
            printf("Invalid input.\nFor referral consider the Menu presented above.\n");
        }
    }
    return 0;
}
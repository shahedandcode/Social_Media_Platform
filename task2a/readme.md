# [Social Media Platform ADT]

### Overview:
This project implements a modular social media platform using Abstract Data Types (ADTs) in C  language.
It supports posting, viewing, deleting, and navigating posts, comments, and replies through a terminal based command interface.

### Features:
Add, view, and delete posts (each with a username and caption).
Add, view, and delete comments to posts.
Add, view, and delete replies to comments (bonus feature).
Navigate posts (next, previous, current).
All posts, comments, and replies are stored as linked lists for dynamic management.

### File Structure:
main.c        Driver program with command line interface
platform.h/c  Platform ADT and all management functions 
post.h/c      Post ADT structure and post specific functions      
comment.h/c   Comment ADT strucutre and comment specific functions
reply.h/c     Reply ADT structure and reply specific functions    

### Commands supported:
create_platform :- Starts the platform, without this no other command runs.
add_post :-        Takes username and caption strings as input and adds respective post.
delete_post :-     Takes int n as input and deletes the nth recent post from the dynamic_list.
view_post :-       Takes int n as input and displays the nth recent post.
cuurent_post,
next_post,
previous_post:-    Uses an iterator called lastviewed post and traverses through the posts.
add_comment :-     Takes username and content strings as input and adds to the last viewed post.
delete_comment :-  Takes int n as input and deletes the nth recent comment from the dynamic_list of comments of the last viewd post.
view_comments:-    Displays all the comments and replies to all comments of the last viewd post.
add_reply:-        Takes username and content strings and int n as inputs and adds to the replies_list of the nth recent comment of the last viewed post.
delete_reply:-     Takes int m, n as inputs and deletes the mth recent reply in the replies_list of the nth recent comment of the last viewed post.
exit:-             Closes the platform;

### Input Output Format:
usernames-> Singlewords(no spaces)
captions and contents-> Text up to specified limit
Error Handling-> Prints meaningfull messages for invalid operation

### Assumptions take:
Usernames are single words without spaces
Text inputs like captions, comments, and replies may contain spaces with maximum length limits enforced
Commands are case-sensitive and must be entered exactly as specified (add_post, view_comments)
Input for commands and other prompts is expected line by line in the terminal as guided throughout.
The platform supports only a single instance running at a time.
Posts, comments, and replies are stored using singly linked lists to allow dynamic add/delete operations.

### Sample Interaction:-
Enter the command:
create_platform
Platform created

Enter the command:
add_post
Enter the username: 
user1
Enter the caption: 
caption1
Post added.

Enter the command:
add_post
Enter the username: 
user2 
Enter the caption: 
caption2
Post added.

Enter the command:
view_post
Enter the post number to be viewed:
1
[user2]: caption2

Enter the command:
add_comment
Enter the username: 
usera
Enter the content: 
commentofa
Comment added.

Enter the command:
add_comment
Enter the username: 
userb
Enter the content: 
commentofb
Comment added.

Enter the command:
add_reply
Enter the username: 
usera
Enter the content: 
replyofa   
Enter the comment number to reply to:
1
Reply added.

Enter the command:
view_comments
usera: commentofa
userb: commentofb
->usera: replyofa

Enter the command:
next_post
[user1]: caption1

Enter the command:
delete_post
Enter the post number to be deleted:
2
Post deleted.

Enter the command:
view_post
Enter the post number to be viewed:
2
Post doesn't exist.

Enter the command:
delete_comment
Enter the comment number to be deleted:
0
Comment couldn't be deleted. 

Enter the command:
exit          
Exiting the platform.
Thank You.

### How to run:-
gcc main.c platform.c post.c comment.c reply.c -o res.exe
./result.exe

### Note:
All dynamic data is freed safely during deletion.
Error handling is implemented according to the errors and safely communicated.
Design is modular and can be extend for future features.

AUTHOR:
SHAHED ALI KHAN
106124114@nitt.edu
NIT TRICHY
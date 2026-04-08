#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>
 

#define BUILTIN		1
#define EXTERNAL	2
#define NO_COMMAND  3

extern char prompt[25];                                                     //to store the prompt "minishell"
extern char input_string[256];                                              //to store the inputs
extern char *builtins[];                                                    //to store the builtin variables
extern char *external_commands[152];                                        //to store external commands
extern pid_t pid;                                                           //to store the pid
extern int status;                                                          // to store the status of wait system call

typedef struct node                                                         //structure for singly linked list (to store the stopped info of fg and bg) 
{
    int data;
    struct node *link;
}SLL;

extern SLL *head ;                                                           //structure head pointer

void scan_input(char *prompt, char *input_string);
char *get_command(char *input_string);
int check_command_type(char *command);
void execute_internal_commands(char *input_string);
void my_handler(int sig_num);
void extract_external_commands(char **external_commands);
void execute_external_commands(char *input_string);

//list functions
int insert_at_first(SLL **head,int data);
int delete_at_first(SLL **head);
void print_data(SLL *head);

#endif

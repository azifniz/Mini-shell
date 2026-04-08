/*
NAME : Azif Nizam
BATCH : 25021A
REG NO : 25021A_008 
DATE : 4-2-2026

PROJECT NAME : MINI SHELL
DESCRIPTION : A command-line application developed in C that implements a Unix-like mini shell.
            The program reads user input, performs command parsing and tokenization, and executes
            built-in commands and external system commands. It supports foreground and background
            process execution, job control (jobs, fg, bg), and multi-stage command pipelines
            using inter-process communication through pipes.

            The project demonstrates Unix process management, signal handling (SIGINT, SIGTSTP,
            SIGCHLD), and system calls such as fork, execvp, and waitpid, with background and
            stopped processes tracked using a linked-list data structure. The design follows a
            modular approach with separate header and source files for input handling, command
            execution, signal processing, and job control to ensure clarity and maintainability.

*/

#include "header.h"

char prompt[25] ="minishell$: ";                                                 
char input_string[256];                                                             //buffer to store input string


int main()
{
    system("clear"); 
    scan_input(prompt,input_string);
    return 0;
}
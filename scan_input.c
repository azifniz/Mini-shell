#include "header.h"

int status = 0;
char *external_commands[152];

void scan_input(char *prompt, char *input_string)                               //function to control the shell
{
    signal(SIGINT,my_handler);                                                  //ctrl + c
    signal(SIGTSTP,my_handler);                                                 //ctrl + z
    signal(SIGCHLD,my_handler);                                                 //child termination
    extract_external_commands(external_commands);

    while(1)                                                                    //infinite shell loop
    {
        printf("\x1b[32m%s\x1b[0m",prompt);                                     //display the prompt
        input_string[0] = '\0';
        scanf("%[^\n]",input_string);                                           //scaning the input
        getchar();
        if(strlen(input_string) == 0) 
        {
        continue;                                                               
        } 

        if(strncmp(input_string,"PS1=",4)==0)                                   //handle the prompt change
        {
            if(strlen(input_string) == 4)
            {
                prompt[0] = '\0';
            }
            else if((strcmp(input_string + 4," "))==0)
            {
                printf("Error: command not found\n");
            }
            else
            {
                strcpy(prompt,input_string+4);
            }
            continue;
        }

        char *cmd = get_command(input_string);                                  //extract the first command
        if(strlen(cmd) == 0) 
        {
            free(cmd);
            continue;
        }

        int type = check_command_type(cmd);                                     //sort the command
        if(type == BUILTIN)                                                     //if builtin
        {
            execute_internal_commands(input_string);
            status =0;
        }
        else if (type == EXTERNAL)                                              //if external
        {
            execute_external_commands(input_string);
        }
        else
        {
            printf("%s: Command not found\n",cmd);
            status = 127 << 8;
        }
        free(cmd);
    }
}
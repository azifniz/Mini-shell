#include "header.h"

char *get_command(char *input_string)                                        //to extract the command from input string
{

    if(input_string == NULL || strlen(input_string) == 0)                    //if input is null or empty
    {
        return NULL;
    }
    int start = 0;
    while(input_string[start] == ' ')                                       //to skip leading spaces
    {
        start++;
    }
        
    int i=start;
    while(input_string[i] != ' ' && input_string[i] != '\0')                //to find the command end
    {
        i++;
    }
    if(i == start)                                                          //if command is empty
    {
        return NULL;
    }

    char *cmd = malloc(i - start + 1);                                      //allocating memmory
    if(cmd == NULL)
    {
        return NULL;
    }
    strncpy(cmd, input_string + start, i - start);
    cmd[i - start] = '\0';
    return cmd;
}

int check_command_type(char *command)                                       //to classify command type
{
    if(command == NULL || strlen(command) == 0)                             //no command
    {
        return NO_COMMAND;
    }
    int i;
    
    for(i=0;builtins[i] != NULL;i++)                                        //checking for builtin cmd
    {
        if(strcmp(command,builtins[i]) == 0)
        {
            return BUILTIN;
        }
    }

    if(external_commands[0] != NULL)
    {
        for(i=0;external_commands[i] != NULL;i++)                           //checking for external cmd
        {
            if(strcmp(command,external_commands[i]) ==0)
            {
                return EXTERNAL;
            }
        }
    }

    char *path = getenv("PATH");                                            //to get the path variable
    if(path != NULL)                                                        //checking for external
    {
        char *path_copy = strdup(path);
        char *dir = strtok(path_copy, ":");
        char full_path[1024];
        
        while(dir != NULL) 
        {
            snprintf(full_path, sizeof(full_path), "%s/%s", dir, command);
            if(access(full_path, X_OK) == 0) 
            {
                free(path_copy);
                return EXTERNAL;
            }
            dir = strtok(NULL, ":");
        }
        free(path_copy);
    }
    return NO_COMMAND;
}



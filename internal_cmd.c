#include "header.h"

void execute_internal_commands(char *input_string)                              //function to handle internal cmd
{
    if((strcmp(input_string,"exit"))==0)                                        // to terminate the shell "exit"
    {
        exit(0);
    }
    else if((strcmp(input_string,"pwd"))==0)                                    //pwd
    {
        char buffer[256];
        if(getcwd(buffer,256) != NULL)                                          //fetched the pwd
        {
            printf("%s\n",buffer);  
        }
        else{
            perror("getcwd failed");
        }
    }
    else if((strncmp(input_string,"cd",2))==0)                                  //cd
    {
        char buffer[256];
        char *path = NULL;
        
        if(strlen(input_string) == 2)                                           //if no path
        {
            path = getenv("HOME");
            if(path == NULL){
                printf("cd: HOME not set\n");
                return;
            }
        }
        else if(input_string[2] == ' ')                                          //if there is path
        {
            path = input_string + 3;
            while(*path == ' ')
            {
                path++;
            }
        }
        else
        {
            printf("cd: invalid syntax\n");
            return;
        }
        
        if(chdir(path) == -1)
        {
            fprintf(stderr, "cd: %s: No such file or directory\n", path);
        }
        else
        {
            if(getcwd(buffer,256) != NULL)
            {
                printf("%s\n",buffer);  
            }
        }
    }
    else if((strcmp(input_string,"echo $$"))==0)                                    //echo $$
    {           
        int pid_val = getpid();                                                     //get the pid
        printf("%d\n",pid_val);
    }
    
    else if((strcmp(input_string,"echo $?"))==0)                                    //echo $?
    {
        if(WIFEXITED(status))                               
        {
            printf("%d\n",WEXITSTATUS(status));                                     //print exit status
        }
        else
        {
            printf("0\n");
        }
    }
    else if((strcmp(input_string, "echo $SHELL")) == 0)                             //echo $SHELL
    {
        char *shell = getenv("SHELL");
        if(shell != NULL)
        {
            printf("%s\n", shell);
        } else 
        {
            printf("SHELL not set\n");
        }
    }
    else if((strcmp(input_string, "jobs"))==0)                                      //jobs
    {
        print_data(head);
    }
    else if((strcmp(input_string,"fg"))==0)                                         //fg
    {
        if(head != NULL)
        {
            pid_t job_pid = head->data;
            pid = job_pid;
            printf("[%d] continued\n", job_pid);
            kill(job_pid,SIGCONT);
            waitpid(job_pid,&status,WUNTRACED);
            if(WIFEXITED(status) || WIFSIGNALED(status))
            {
                delete_at_first(&head);
            }
            pid = -1;
        }
        else
        {
            printf("fg: no current job\n");
        }
    }
    else if((strcmp(input_string,"bg"))==0)                                         //bg
    {
        if(head != NULL)
        {
            pid_t bg_pid = head->data;
            printf("[%d] continued\n", bg_pid);
            kill(bg_pid,SIGCONT);
            delete_at_first(&head); 
        }
        else
        {
            printf("bg: no current job\n");
        }
    }
}
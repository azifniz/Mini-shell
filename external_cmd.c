#include "header.h"

void extract_external_commands(char **external_commands)                    //function to extract and store the external cmd
{
    FILE *fd =  fopen("./ext_cmd.txt","r");                                 //opening the file
    if(fd == NULL)
    {
        perror("fopen");
        external_commands[0] = NULL;
        return;
    }

    char buffer[256];
    int size =0;                                                            //number of commands
    while(fgets(buffer,sizeof(buffer),fd) && size < 151)                    //loop to read line by line
    {
        int len = strlen(buffer);
        if(len >0 && (buffer[len -1] == '\n' || buffer[len-1] == '\r'))         //to remove "\n" or "\r"
        {
            buffer[len-1] = '\0';
            len--;
        }

        external_commands[size] =  malloc(len + 1);                         //allocate memmory
        if(external_commands[size]== NULL)
        {
            fclose(fd);
            external_commands[size] = NULL;
            return;
        }

        strcpy(external_commands[size],buffer);                             //copy to allocated memmory
        size++;
    }
    external_commands[size] = NULL;                                         //null terminate
    fclose(fd); 
}


void execute_external_commands(char *input_string)                          //function to execute external command
{
    char *commands[100];                                                    //argv for execvp
    int arg_count =0;                                                       //number of tokens
    char input[256];                                                        //temp buff
    strcpy(input, input_string);

    int background = 0;
    int len = strlen(input);
    for(int i = len - 1; i >= 0; i--)                                       //scan from the end of the input
    {
        if(input[i] == '&')                                                 //remove "&"
        {
            background = 1;
            input[i] = ' ';                                                 // Replace & with space
            break;
        }
        else if(input[i] != ' ')
        {
            break; 
        }
    }

    char *token = strtok(input, " ");
    while(token != NULL && arg_count < 99)                                  //loop to tekenize input to make argv for execvp
    {
        commands[arg_count++] = token;
        token = strtok(NULL," ");
    }
    commands[arg_count] = NULL;


    int found =0;
    for(int i=0;i<arg_count;i++)                                            //checking for pipe
    {
        if((strcmp(commands[i],"|"))==0)
        {
            found =1;
            break;
        }
    }

    if(found ==0)                                                           //if pipe found
    {
        pid = fork();
        if (pid < 0)
        {
            perror("fork failed");
            return;
        }
        else if (pid == 0)                                                  //child process
        {
            signal(SIGINT, SIG_DFL);                                        //reset signals to default
            signal(SIGTSTP, SIG_DFL);
            signal(SIGCHLD, SIG_DFL);
            execvp(commands[0], commands);
            perror("exec failed");
            exit(1);
        }   
        else                                                                //parent process
        {
            if(background)                                                  //if bg
            { // dont wait for bg jobs
                printf("[%d]\n", pid);
                insert_at_first(&head, pid);                                //store pid to list
                pid =-1;
            }
            else                                                            //fg
            {
                waitpid(pid, &status, WUNTRACED);                           //wait for child

                if(!WIFSTOPPED(status))
                {
                    pid = -1;
                }
            }
        }
    }
    else                                                                    //if no pipe
    {
        int arr[arg_count];
        int count =0;
        int pipe_count =0;
        int i=0;

        arr[count++] =0;
        for(i=0;i<arg_count;i++)
        {
            if(strcmp(commands[i],"|")==0)
            {
                commands[i] = NULL;
                arr[count++] = i+1;
                pipe_count++;
            }
        }

        int fd1[2],fd2[2];                                                  //for pipe
        for(i=0;i<=pipe_count;i++)
        {
            if(i <pipe_count)
            {
                if(pipe(fd2)== -1)
                {
                    perror("pipe");
                    exit(1);
                }
            }
            pid = fork();
            if(pid == 0)                                                    //child
            {
                if(i > 0)
                {
                    dup2(fd1[0], STDIN_FILENO);
                    close(fd1[0]);
                    close(fd1[1]);
                }
                if(i < pipe_count)
                {
                    dup2(fd2[1], STDOUT_FILENO);
                    close(fd2[0]);
                    close(fd2[1]);
                }
                execvp(commands[arr[i]], commands + arr[i]);
                exit(1);
            }
            else if(pid > 0)
            {
                if(i > 0)
                {
                    close(fd1[0]);
                    close(fd1[1]);
                }
                fd1[0] = fd2[0];
                fd1[1] = fd2[1];
            }
            else
            {
                perror("fork");
                exit(1);
            }
        }
        if(pipe_count >0)
        {
            close(fd1[0]);
            close(fd1[1]);
        }

        for(i = 0; i <= pipe_count; i++)                                    //wait for all pipes
        {
            wait(&status);
        }
        pid = -1;
        return;
    }
}
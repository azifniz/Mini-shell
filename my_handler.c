#include "header.h"


pid_t pid = -1;                                                         //intitiating it to -1
SLL *head = NULL;

void my_handler(int signum)                                            //custom signal handler function
{   
    if(signum == SIGINT)                                                //ctrl + c
    {
        if(pid >0)
        {
            kill(pid,SIGINT);                                           //terminate foregrounf process
            pid = -1;
            printf("\n");
        }
        else
        {
            printf("\n\x1b[32m%s\x1b[0m", prompt);
            fflush(stdout);
        }
    }
    else if(signum == SIGTSTP)                                          //ctrl + z
    {
        if (pid >0)                                                     //if there is fg process
        {
            SLL *temp = head;
            int found = 0;
            while(temp != NULL)                                         //traverse  the job list
            {
                if(temp->data == pid)
                {
                    found = 1;
                    break;
                }
                temp = temp->link;
            }
            if(!found)                                                  //if job not found adding to list
            {
                insert_at_first(&head,pid);
            }
            printf("\n");
        }
        else
        {
            printf("\n\x1b[32m%s\x1b[0m", prompt);
            fflush(stdout);
        }
    }
    else if(signum == SIGCHLD)                                          //child termination
    {
        int child_status;
        pid_t child_pid = waitpid(-1, &child_status, WNOHANG);
        if(child_pid > 0)
        {
            status = child_status;
            if(child_pid == pid)
            {
                pid = -1;
            }
            SLL *temp = head;
            SLL *prev = NULL;
            while(temp != NULL)
            {
                if(temp->data == child_pid)
                {
                    if(prev == NULL)
                    {
                        delete_at_first(&head);
                    }
                    else
                    {
                        prev->link = temp->link;
                        free(temp);
                    }
                    break;
                }
                prev = temp;
                temp = temp->link;
            }
        }
    }
}
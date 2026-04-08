#include "header.h"

int insert_at_first(SLL **headop, int data)                                 //insert at first
{
    SLL *new = malloc(sizeof(SLL));
    if(new == NULL)
    {
        return 0;
    }
    new->data = data;
    new->link = NULL;

    if(*headop == NULL)
    {
        *headop = new;
        return 1;
    }
    new->link = *headop;
    *headop = new;
    return 1;
}

int delete_at_first(SLL **headop)                                           //delete at first
{
    if(*headop == NULL)
    {
        return 0;
    }
    SLL *temp = *headop;
    *headop = temp->link;
    free(temp);
    return 1;
}

void print_data(SLL *headop)                                                //print the list
{
    if(headop == NULL)
    {
        printf("No Jobs\n");
        return;
    }
    SLL *temp = headop;
    int job_num = 1;
    while(temp != NULL)
    {
        printf("%d ",temp->data);
        temp = temp->link;
        job_num++;
    }
    printf("\n");
}
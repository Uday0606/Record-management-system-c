#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "record.h"

void clear_buffer(void)
{
    int c;
    while((c=getchar())!='\n' && c!=EOF);
}

struct record *insert_at_begin(struct record *head)
{
    struct record *newnode=(struct record*)malloc(sizeof(struct record));

    printf("Enter ID: ");
    scanf("%d",&newnode->id);
    clear_buffer();

    printf("Enter Name: ");
    fgets(newnode->name,sizeof(newnode->name),stdin);
    newnode->name[strcspn(newnode->name,"\n")]='\0';

    printf("Enter status (1=ACTIVE,0=INACTIVE): ");
    scanf("%d",&newnode->status);
    clear_buffer();

    printf("Enter value: ");
    scanf("%f",&newnode->value);
    clear_buffer();

    newnode->next=head;
    head=newnode;
    return head;
}

struct record *insert_at_end(struct record *head)
{
    struct record *newnode,*temp;
    newnode=(struct record*)malloc(sizeof(struct record));
    if(newnode==NULL)
    {
        printf("Memory allocation failed\n");
        return head;
    }

    printf("Enter ID: ");
    scanf("%d",&newnode->id);
    clear_buffer();

    printf("Enter Name: ");
    fgets(newnode->name,sizeof(newnode->name),stdin);
    newnode->name[strcspn(newnode->name,"\n")]='\0';

    printf("Enter status (1=ACTIVE,0=INACTIVE): ");
    scanf("%d",&newnode->status);
    clear_buffer();

    printf("Enter value: ");
    scanf("%f",&newnode->value);
    clear_buffer();

    newnode->next=NULL;
    
    //Empty list
    if(head==NULL)
    {
        return newnode;
    }

    //traverse to last node
    temp=head;
    while(temp->next!=NULL)
    {
        temp=temp->next;
    }
    temp->next=newnode;
    return head;
}

struct record *insert_at_position(struct record *head)
{
    struct record *newnode,*temp=head;
    int count=0,pos,i=1;
    while(temp!=NULL)
    {
        count++;
        temp=temp->next;
    }
    temp=head;

    printf("Enter the position\n");
    scanf("%d",&pos);
    clear_buffer();

    if(pos==1)
    {
        return insert_at_begin(head);
    }
    if(pos<1||pos>count+1)
    {
        printf("invalid position\n");
        return head;
    }
    while(i<pos-1)
    {
        temp=temp->next;
        i++;
    }

    newnode=(struct record*)malloc(sizeof(struct record));
    printf("Enter ID: ");
    scanf("%d",&newnode->id);
    clear_buffer();

    printf("Enter Name: ");
    fgets(newnode->name,sizeof(newnode->name),stdin);
    newnode->name[strcspn(newnode->name,"\n")]='\0';

    printf("Enter status (1=ACTIVE,0=INACTIVE): ");
    scanf("%d",&newnode->status);
    clear_buffer();

    printf("Enter value: ");
    scanf("%f",&newnode->value);
    clear_buffer();

    newnode->next=temp->next;
    temp->next=newnode;
    return head;

}

struct record *delete_at_begin(struct record *head)
{
    struct record *temp=head;
    //Empty list
    if(head==NULL)
    {
        printf("Record is empty\n");
    }
    else
    {
        head=head->next;
        free(temp);
        printf("Record deleted from beginning\n");
    }
    return head;
}

struct record *delete_at_end(struct record *head)
{
    struct record *temp=head,*prev;

    //if empty
    if(head==NULL)
    {
        printf("Record is Empty.Nothing to delete\n");
        return head;
    }

    //if only one record

    if(head->next==NULL)
    {
        free(head);
        printf("Last record deleted\n");
        return NULL;
    }

    while(temp->next!=NULL)
    {
        prev=temp;
        temp=temp->next;
    }
    prev->next=NULL;
    free(temp);
    printf("Last record deleted\n");
    return head;
}
struct record *delete_at_position(struct record *head)
{
    struct record *temp=head,*nextnode;
    int count=0,pos,i=1;

    if(head==NULL)
    {
        printf("Record is Empty.Nothing to delete\n");
        return head;
    }

    while(temp!=NULL)
    {
        count++;
        temp=temp->next;
    }

    temp=head;

    printf("Enter the position\n");
    scanf("%d",&pos);
    clear_buffer();

    if(pos<1||pos>count)
    {
        printf("Invalid position\n");
        return head;
    }

    if(pos==1)
    {
        return delete_at_begin(head);
    }
    while(i<pos-1)
    {
        temp=temp->next;
        i++;
    }

    nextnode=temp->next;
    temp->next=nextnode->next;
    free(nextnode);
    printf("Record deleted at position%d\n",pos);
    return head;

}
void display_records(struct record *head)
{
    struct record *temp=head;
    if(temp==NULL)
    {
        printf("No records\n");
        return ;
    }

    while(temp!=NULL)
    {
        printf("ID:%d Name:%s Status:%d Value:%.2f\n",temp->id,temp->name,temp->status,temp->value);
        temp=temp->next;
    }
}

void save_to_file(struct record *head)
{
    struct record *temp=head;
    FILE *fp=NULL;
    fp=fopen("records.txt","w");
    if(fp==NULL)
    {
        perror("Error in fail opening");
        return;
    }

    while(temp!=NULL)
    {
        fprintf(fp,"%d %s %d %.2f\n",temp->id,
            temp->name,
            temp->status,
            temp->value);
            temp=temp->next;
    }
    fclose(fp);
    printf("Records saved to file successfully\n");
}

struct record *load_from_file(void)
{
    struct record *head=NULL,*temp=NULL,*newnode;
    FILE *fp;

    fp=fopen("records.txt","r");
    if(fp==NULL)
    {
        perror("No previous file found\n");
        return NULL;
    }

    while(1)
    {
        newnode=(struct record*)malloc(sizeof(struct record));

        if(fscanf(fp,"%d %49s %d %f",
        &newnode->id,newnode->name,
        &newnode->status,&newnode->value)!=4)
        {
            free(newnode);
            break;
        }
        newnode->next=NULL;
        if(head==NULL)
        {
            head=temp=newnode;
        }
        else
        {
            temp->next=newnode;
            temp=newnode;
        }

    }
    fclose(fp);
    printf("Records loaded from file sucessfully\n");
    return head;
}
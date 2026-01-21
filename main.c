#include<stdio.h>
#include "record.h"

int main()
{
    struct record *head=NULL;
    int choice;

    head=load_from_file();//Auto load
    while(1)
    {
        printf("\n-- Record Management System\n");
        printf("1.Insert record at beginning\n");
        printf("2.Insert record at end\n");
        printf("3.Insert at position\n");
        printf("4.Delete record at begining\n");
        printf("5.Delete record at end\n");
        printf("6.Delete record at position\n");
        printf("7.Display record\n");
        printf("0.Exit\n");
        printf("Enter choice:");
        scanf("%d",&choice);
        clear_buffer();

        switch (choice)
        {
            case 1:
            head=insert_at_begin(head);
            break;

            case 2:
            head=insert_at_end(head);
            break;

            case 3:
            head=insert_at_position(head);
            break;

            case 4:
            head=delete_at_begin(head);
            break;

            case 5:
            head=delete_at_end(head);
            break;

            case 6:
            head=delete_at_position(head);
            break;

            case 7:
            display_records(head);
            break;

            case 0:
            save_to_file(head);
            printf("Data saved.Exiting program\n");
            return 0;

            default:
            printf("Invalid choice!\n");
        }
    }
}
#ifndef RECORD_H
#define RECORD_H

#define ACTIVE 1
#define INACTIVE 0

struct record
{
    int id;
    char name[20];
    int status;
    float value;
    struct record *next;
};

/*function declarations*/
void clear_buffer(void);
struct record *insert_at_begin(struct record *head);
struct record *insert_at_end(struct record *head);
struct record *insert_at_position(struct record *head);
struct record *delete_at_begin(struct record *head);
struct record *delete_at_end(struct record *head);
struct record *delete_at_position(struct record *head);
void display_records(struct record *head);

//File handling
void save_to_file(struct record *head);
struct record *load_from_file(void);

#endif
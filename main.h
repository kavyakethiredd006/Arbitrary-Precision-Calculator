#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} Dlist;


int read_and_validate(int argc, char *argv[]);
int is_num(char *str);  
int convert_string_to_list(const char *str, Dlist **head);
void print_list(Dlist *head);
void print_number(Dlist *head);
int addition(Dlist **head1, Dlist **head2, Dlist **result,Dlist **tail1,Dlist **tail2, Dlist **rtail);
int subtraction(Dlist **head1, Dlist **head2, Dlist **result, Dlist **tail1, Dlist **tail2, Dlist **rtail);
int multiplication(Dlist **head1, Dlist **head2, Dlist **result,  Dlist **tail1, Dlist **tail2, Dlist **rtail);
int division(Dlist **head1, Dlist **head2, Dlist **result,Dlist **tail1, Dlist **tail2, Dlist **rtail);
int insert_first(Dlist **head, Dlist **tail, int data);
int compare(Dlist *head1, Dlist *head2); 
void insert_last(Dlist **head, Dlist **tail, int data);
void free_list(Dlist **head, Dlist **tail);

#endif
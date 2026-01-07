#ifndef INVERTED_H
#define INVERTED_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 1
#define FAILURE 0
#define SIZE 27

extern int create_flag;
extern int update_flag;

typedef struct sub
{
    int word_count;
    char file_name[50];
    struct sub *slink;
}sub_node;

typedef struct main
{
    int file_count;
    char word[50];
    struct main *mlink;
    sub_node *slink;
}main_node;

typedef struct node
{
    char f_name[25];
    struct node *link;
}file_node;

int validation(int argc, char *argv[], file_node **headf);
int create(main_node *hash[],file_node *headf);
int insert_word(main_node *hash[],char *word,char *filename);
int hash_func(char *word);
int display(main_node *hash[]);
int update(file_node **headf, main_node *hash[SIZE], char *fname);
int search(main_node *hash[]);
int save(main_node *hash[]);
int display_file_list(file_node *head);
#endif
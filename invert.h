#ifndef INVERT_H
#define INVERT_H

#include <stdio.h>
#include <stdlib.h>
#include<string.h>

#define WORD_SIZE 100
#define FNAME_SIZE 100
#define SUCCESS 1
#define FAILURE 0

typedef struct sub
{
int word_count;
char f_name[FNAME_SIZE];
struct sub *link;
}subnode_t;

typedef struct file
{
char filename[WORD_SIZE];
struct file *link;
}filenames_t;


typedef struct mainnode
{
int file_count;
char word[WORD_SIZE];
struct mainnode *mainlink;
struct sub *sublink;
} mainnode_t;

typedef struct hashtable
{
int index;
 mainnode_t *link;
} hash_t;


int validate(int, char **, filenames_t **);
int is_txt(char *,int);
int is_file_empty(char *);
int file_open(char *);
void insert_last(filenames_t **,char *);
int check_duplicate(filenames_t *,char *);
void print(filenames_t *);
void create_HT(hash_t *, int );
int create_databse(filenames_t ** ,hash_t [] );
void display(hash_t []);
void search(hash_t []);
int save(hash_t []);
int is_backup_file(char *);
int update(hash_t []);
int is_file_present(hash_t [],char *);
int delete_first(filenames_t **);
int load(hash_t [], const char *);
#endif


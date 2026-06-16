#ifndef DATA
#define DATA
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define SUCCESS 0
#define FAILURE -1
#define INVALID -2
#define SIZE 30
typedef struct Flist
{
    char  f_name[SIZE];
    struct Flist * link;
}Flist;

typedef int data;

typedef struct SubNode
{
    char f_name[SIZE];
    int w_count;
    struct SubNode * sub_link;
}SN;

typedef struct MainNode
{
    char word[SIZE];
    int f_count;
    SN * sb_node;
    struct MainNode * main_link;

}MN;


typedef struct HashTable
{
    int index;
    MN * link;
    
}HT;

#endif
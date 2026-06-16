#include "data.h"
int Create_Database(Flist * head,HT * h_arr,int h_size);
int add_word(HT * h_arr,int h_size,const char * word,char * fname);
MN * create_nw(const char * word,const char * fname);
SN * create_sb(const char* fname);

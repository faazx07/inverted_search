#include "data.h"
int update_database(Flist ** head,HT * h_arr,int h_size,const char * fname);
int validate_ufile(const char * fname);

MN * create_mn(const char * word,int f_count);
SN * create_sn(const char * fname,int w_count);

int add_file(Flist ** head,const char * fname);

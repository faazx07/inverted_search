#include "data.h"
int validate_input(int argc,char * argv[],Flist ** Fl);
int validate_fname(const char * fname,Flist ** Fl);
int insert_first(const char * fname,Flist ** Fl);
int print_list(Flist ** head);
int intialize_hash(HT * h_arr,int size);
int exit_p(Flist ** head,HT * h_arr,int size);
void remove_common_files(Flist **list1, Flist *list2);

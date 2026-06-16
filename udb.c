#include "udb.h"
#define WORD_SIZE 30
#define FILE_SIZE 30
#define FILE_COUNT 30

// Updates database from a saved database file
int update_database(Flist **head, HT *h_arr, int h_size, const char *fname)
{
    // Validate update file format
    if (validate_ufile(fname) == FAILURE)
        return FAILURE;

    FILE *fptr = fopen(fname, "r");
    if (!fptr)
    {
        printf("\nUpdate File couldn't be opened!");
        return FAILURE;
    }

    int index, fcount, wcount;
    char word[WORD_SIZE];
    char file[FILE_SIZE];

    // Read each main node entry from file
    while (fscanf(fptr, " #%d;%29[^;];%d;", &index, word, &fcount) == 3)
    {
        if (index < 0 || index >= h_size)
            break;

        
        MN *new_mn = create_mn(word, fcount);
        if (!new_mn)
            break;

        // Insert main node at hash index
        new_mn->main_link = h_arr[index].link;
        h_arr[index].link = new_mn;

        for (int i = 0; i < fcount; i++)
        {
            if (fscanf(fptr, "%29[^;];%d;", file, &wcount) != 2)
                break;

            // Add file to file list
            add_file(head, file);

            // Create sub node
            SN *new_sn = create_sn(file, wcount);
            if (!new_sn)
                break;

            new_sn->sub_link = new_mn->sb_node;
            new_mn->sb_node = new_sn;
        }

        
        fscanf(fptr, "#");
    }

    fclose(fptr);
    return SUCCESS;
}

// Validates update file start and end markers
int validate_ufile(const char * fname)
{
    FILE * fptr = fopen(fname,"r");
    if(!fptr)
    {
        printf("\nUpdate File couldn't be opened!");
        return FAILURE;
    }

    // Read first character
    char start = fgetc(fptr);

    // Read last character
    fseek(fptr, -1, SEEK_END);
    char end = fgetc(fptr);

    if(end == '\n')
    {
        fseek(fptr, -2, SEEK_END);
        end = fgetc(fptr);
    }

    fclose(fptr);
    
    if(start == '#' && end == '#')
        return SUCCESS;

    return FAILURE;
}

// Creates a main node
MN * create_mn(const char * word,int f_count)
{
    MN * new_node = malloc(sizeof(MN));
    if(!new_node) return NULL;

    strcpy(new_node->word,word);
    new_node->f_count = f_count;
    new_node->main_link = NULL;
    new_node->sb_node = NULL;

    return new_node;
}

// Creates a sub node
SN * create_sn(const char * fname,int w_count)
{
    SN * new_node = malloc(sizeof(SN));
    if(!new_node) return NULL;

    strcpy(new_node->f_name,fname);
    new_node->w_count = w_count;
    new_node->sub_link = NULL;

    return new_node;
}

// Adds file name to file list if not present
int add_file(Flist ** head,const char * fname)
{
    Flist * temp = *head;
    while(temp)
    {
        // Check for duplicate file
        if(strcmp(temp->f_name,fname) == 0)
        {
            return FAILURE;
        }
        temp = temp->link;
    }

    // Create new file node
    Flist * new_node = malloc(sizeof(Flist));
    if(!new_node) return FAILURE;

    strcpy(new_node->f_name,fname);
    new_node->link = NULL;

    if(*head == NULL)
    {
        *head = new_node;
        return SUCCESS;
    }
    else
    {
        // Insert at beginning
        Flist * temp = *head;
        *head = new_node;
        new_node->link = temp;
    }
    return SUCCESS;
}

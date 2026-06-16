#include "cdb.h"
#define SIZE_W 30

// Creates the database by reading all files from the file list
int Create_Database(Flist * head,HT * h_arr,int h_size)
{
    Flist * temp = head;
    while(temp)
    {
        // Open each file in read mode
        FILE * fptr = fopen(temp->f_name,"r");
        if (!fptr)
        {
            temp = temp->link;
            continue;
        }

        int index = 0;
        char word[SIZE_W],ch;

        // Read file character by character
        while ((ch = fgetc(fptr)) != EOF)
        {
            // delim detected
            if(ch == ' ' || ch == '\n')
            {
                if(index != 0)
                {
                    word[index] = '\0';
                    index = 0;
                    add_word(h_arr,h_size,word,temp->f_name);
                }
            }
            else
            {
                
                word[index++] = ch;
            }
        }

        // Handle last word in file
        if (index != 0)
        {
            word[index] = '\0';
            add_word(h_arr, h_size, word, temp->f_name);
        }

        fclose(fptr);
        temp = temp->link;
    }
    
    return SUCCESS;
}

// Adds a word into the hash table
int add_word(HT * h_arr,int h_size,const char * word,char * fname)
{
    int index;

    // Decide hash index based on first character
    if(word[0] >= '0' && word[0] <= '9')
    {
        index = 26;
    }
    else if(word[0] >= 'a' && word[0] <= 'z')
    {
        index = word[0] - 'a';
    }
    else if(word[0] >= 'A' && word[0] <= 'Z')
    {
        index = word[0] - 'A';
    }
    else
    {
        index = 27;
    }

    // If no word exists at this index
    if(h_arr[index].link == NULL)
    {
        MN * new_word = create_nw(word,fname);
        h_arr[index].link = new_word;
        return SUCCESS;
    }
    else
    {
        MN * m_temp =  h_arr[index].link;

        // Traverse main nodes
        while(m_temp)
        {
            // Word already exists
            if(strcmp(m_temp->word,word) == 0)
            {
                SN * s_temp = m_temp->sb_node;

                // Check file list
                while(s_temp)
                {
                    if(strcmp(s_temp->f_name,fname) == 0)
                    {
                        s_temp->w_count++;
                        return SUCCESS;
                    }
                    s_temp = s_temp->sub_link;
                }

                // New file for existing word
                SN * new_sb = create_sb(fname);
                s_temp = m_temp->sb_node;
                new_sb->sub_link = s_temp;
                m_temp->sb_node = new_sb;
                m_temp->f_count++;
                return SUCCESS;
            }
            m_temp = m_temp->main_link;
        }

        // New word at this index
        MN * new_word = create_nw(word,fname);
        MN * temp = h_arr[index].link;
        new_word->main_link = temp;
        h_arr[index].link = new_word;
        return SUCCESS;
    }
}

// Creates a new main node 
MN * create_nw(const char * word,const char * fname)
{
    MN * new_word = malloc(sizeof(MN));
    if(!new_word) return NULL;

    strcpy(new_word->word,word);
    new_word->f_count = 1;
    new_word->main_link = NULL;
    
    // Create first sub node
    new_word->sb_node = malloc(sizeof(SN));
    strcpy(new_word->sb_node->f_name,fname);
    new_word->sb_node->w_count = 1;
    new_word->sb_node->sub_link = NULL;

    return new_word;
}

// Creates a new sub node 
SN * create_sb(const char* fname)
{
    SN * new_sb = malloc(sizeof(SN));
    if(!new_sb) return NULL;

    strcpy(new_sb->f_name,fname);
    new_sb->w_count = 1;
    new_sb->sub_link = NULL;
    
    return new_sb;
}

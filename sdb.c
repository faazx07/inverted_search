#include "sdb.h"   

int save_database(HT * hash_arr,int h_size,const char * fname)
{
    FILE * fptr = fopen(fname,"w");   // Open output file
    if(!fptr)
    {
        return FAILURE;
    }
    
    for(int i = 0 ; i < h_size ; i++) 
    {
        MN * temp = hash_arr[i].link;
        if(!temp)
        {
            continue;
        }
        
        while(temp)                  // Traverse main nodes
        {
  
            fprintf(fptr,"#%d;%s;%d;",i,temp->word,temp->f_count); // Write word data
            SN * s_temp = temp->sb_node;
            while (s_temp)           // Traverse sub-nodes
            {
                fprintf(fptr,"%s;%d;",s_temp->f_name,s_temp->w_count); // Write file data
                s_temp = s_temp->sub_link;
            }
            
            fprintf(fptr,"#\n");     // End of word 
            temp = temp->main_link;
        }
        
    }
    
}

int display_database(HT * hash_arr,int h_size)
{
    if(hash_arr == NULL) return FAILURE; // Validate hash table
    for(int i = 0 ; i < h_size ; i++)    // Traverse hash table
    {
        MN * temp = hash_arr[i].link;
        if(!temp)
        {
            continue;
        }
        
        while(temp)                     
        {
            printf("Index:%d Word:%s FileCount:%d ",i,temp->word,temp->f_count);
            SN * s_temp = temp->sb_node;
            while (s_temp)              // Traverse sub-nodes
            {
                printf("FileName:%s WordCount:%d ",s_temp->f_name,s_temp->w_count);
                s_temp = s_temp->sub_link;
            }
            
            printf("\n");               // New line per word
            temp = temp->main_link;
        }
        
    }
    return SUCCESS;
}

int search_database(HT * hash_arr,int h_size,const char * word)
{
    if(hash_arr == NULL) return FAILURE; 
    for(int i = 0 ; i < h_size ; i++)    
    {
        MN * temp = hash_arr[i].link;
        if(!temp)
        {
            continue;
        }
        
        while(temp)                     // Traverse main nodes
        {
            if(strcmp(temp->word,word) == 0) // Match word
            {
                printf("Index:%d Word:%s FileCount:%d ",i,temp->word,temp->f_count);
                SN * s_temp = temp->sb_node;
                while (s_temp)          // Traverse sub-nodes
                {
                    printf("FileName:%s WordCount:%d ",s_temp->f_name,s_temp->w_count);
                    s_temp = s_temp->sub_link;
                }
                
                printf("\n");
                
                return SUCCESS;          // Word found
            }
            temp = temp->main_link;
        }
        
    }
    return FAILURE;                      // Word not found
}

#include "data.h"          
#include "operations.h"   

int validate_input(int argc,char * argv[],Flist ** head)
{
    
    int count = 1, skip_flag;   // Counter for argv traversal
    if(argc < 2)               // Check minimum arguments
    {
        return FAILURE; 
    }
    while(count < argc)        // Loop through input files
    {

        if(validate_fname(argv[count],head) == FAILURE) // Validate file
        {
            count++;
            continue;
        }
        
        if(insert_first(argv[count],head) == FAILURE) return FAILURE; // Insert file
        count++;
    }
    
    
    return SUCCESS;
}

int validate_fname(const char * fname,Flist ** head)
{
    
    if(strstr(fname,".txt") == NULL ) // Check extension
    {
        printf("\nFile [%s] has Invalid File Extention",fname);
        return FAILURE;
    }
    if(strcmp(strstr(fname,".txt"),".txt") != 0) // Ensure .txt at end
    {
        printf("\nFile [%s] has Invalid File Extention",fname);
        return FAILURE;
    }
    Flist * temp = *head;       // Traverse existing file list
    while(temp)
    {
        if(strcmp(temp->f_name,fname) == 0) // Check duplicate file
        {
            printf("\nFile [%s] already exists",fname);
            return FAILURE;
        }
        temp = temp->link;
    }
    
    FILE * FPTR = fopen(fname,"r"); // Open file
    
    if(FPTR == NULL)            // Check file existence
    {
        printf("\nFile [%s] is not present in the directory",fname);
        return FAILURE;
    }
    fseek(FPTR, 0, SEEK_END);   // Move to end
    if(ftell(FPTR) == 0)        // Check empty file
    {
        printf("\nFile [%s] is empty",fname);
        fclose(FPTR);
        return FAILURE;
    }
    fclose(FPTR);
   
    return SUCCESS;
    
}

int insert_first(const char * fname,Flist ** head)
{
    
    Flist * new_node = malloc(sizeof(Flist)); // Allocate new node
    if(!new_node) return FAILURE;
    
    strcpy(new_node->f_name,fname); // Copy filename
    new_node->link = NULL;

    if(*head == NULL)           // Insert first node
    {
        *head = new_node;
        return SUCCESS;
    }
    new_node->link = *head;     // Insert at beginning
    *head = new_node;
    
    return SUCCESS;
}

int print_list(Flist ** head)   // Print file list
{
    
    Flist * temp = *head;       // Start from head
    
    while(temp)
    {
        printf("-%s-",temp->f_name); // Print filename
        temp = temp->link;
    }
    
    return SUCCESS;
}

int intialize_hash(HT * h_arr,int size)
{

    for(int i = 0 ; i < size ; i++) // Initialize hash table
    {
        h_arr[i].index = i;
        h_arr[i].link = NULL;
    }
    return SUCCESS;
}

int exit_p(Flist **head, HT *h_arr, int size)
{
  
    Flist *f_temp;
    while (*head)               // Free file list
    {
        f_temp = *head;
        *head = (*head)->link;
        free(f_temp);
    }

    
    for (int i = 0; i < size; i++) // Free hash table
    {
        MN *m_temp = h_arr[i].link;

        while (m_temp)
        {
            
            SN *s_temp = m_temp->sb_node;
            while (s_temp)      // Free sub-nodes
            {
                SN *s_free = s_temp;
                s_temp = s_temp->sub_link;
                free(s_free);
            }

            
            MN *m_free = m_temp; // Free main node
            m_temp = m_temp->main_link;
            free(m_free);
        }

        h_arr[i].link = NULL;
    }

    return SUCCESS;
}

void remove_common_files(Flist **list1, Flist *list2)
{
    if (!list1 || !*list1 || !list2) // Validate lists
        return;

    Flist *curr = *list1;       
    Flist *prev = NULL;

    while (curr)
    {
        int found = 0;
        Flist *t = list2;       


        while (t)
        {
            if (strcmp(curr->f_name, t->f_name) == 0) // Match filename
            {
                found = 1;
                break;
            }
            t = t->link;
        }

        if (found)
        {
            
            Flist *del = curr;  // Delete matching node

            if (prev == NULL)
                *list1 = curr->link;
            else
                prev->link = curr->link;

            curr = curr->link;
            free(del);
        }
        else
        {
            prev = curr;        
            curr = curr->link;
        }
    }
}

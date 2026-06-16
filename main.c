#include "data.h"        // Data structures
#include "operations.h" 
#include "cdb.h"        
#include "sdb.h"        
#include "udb.h"        

int create_flag = 0;    // Tracks database creation
int update_flag = 0;    // Tracks database update

int main(int argc, char * argv[])
{
    int choice;                         
    Flist * f_head = NULL;              // File list for update
    Flist * f_head1 = NULL;             // File list for create
    HT hash_arr[28];                    
    intialize_hash(hash_arr,28);        // Initialize hash table

    while(1)                            // Menu loop
    {
        printf("\nMENU :\n1. Create Database\n2. Display Database\n3. Search Database\n4. Save Database\n5. Update Database\n6. Exit\n");
        printf("\nEnter your choice : ");
        scanf ("%d",&choice);

        switch(choice)                  // Handle menu choice
        {
            case 1:
            {
                if(create_flag == 0)    // Create only once
                {
                    if(validate_input(argc,argv,&f_head1) == FAILURE)
                    {
                        printf("\nInvalid File Parameters");
                        return FAILURE;
                    }
                    remove_common_files(&f_head1,f_head); // Avoid duplicate files
                    Create_Database(f_head1,hash_arr,28); // Build database
                    printf("\nSuccessfully created database");
                    create_flag = 1;
                }
                else
                {
                    printf("\nError:Database already created!");
                }
                break;
            }
            case 2:
            {
                if(create_flag || update_flag) // Check database status
                {
                    display_database(hash_arr,28);
                }
                else
                {
                    printf("\nError:Database not created or updated!");
                }
                break;
            }
            case 3:
            {
                if(create_flag || update_flag) // Search only if available
                {
                    char s_word[SIZE];
                    printf("\nEnter the word to search: ");
                    scanf("%s",s_word);
                    if(search_database(hash_arr,28,s_word) == FAILURE)
                    {
                        printf("\nData not found!");
                    }
                }
                else
                {
                    printf("\nError:Database not created or updated!");
                }
                break;
            }
            case 4:
            {
                char fname[SIZE];
                if(create_flag || update_flag) // Save database to file
                {
                    while(1)
                    {
                        printf("\nEnter the name of the Output File : ");
                        scanf("%s",fname);
                        if(strstr(fname,".txt") == NULL || strcmp(strstr(fname,".txt"),".txt") != 0)
                        {
                            printf("\nFile [%s] has Invalid File Extention",fname);
                            continue;
                        }
                        break;
                    }
                    save_database(hash_arr,28,fname);
                    printf("\nSuccessfully saved file!");
                }
                else
                {
                    printf("\nError:Database not created or updated!");
                }
                break;
            }
            case 5:
            {
                char fname[SIZE];
                if(!create_flag && !update_flag) // Update only if new
                {
                    while(1)
                    {
                        printf("\nEnter the name of the input File : ");
                        scanf("%s",fname);
                        if(strstr(fname,".txt") == NULL || strcmp(strstr(fname,".txt"),".txt") != 0)
                        {
                            printf("\nFile [%s] has Invalid File Extention",fname);
                            continue;
                        }
                        break;
                    }
                    if(update_database(&f_head,hash_arr,28,fname) == FAILURE)
                    {
                        printf("\nError:Invalid input file format");
                    }
                    else
                    {
                        printf("\nSuccessfully updated database");
                        update_flag = 1;
                    }
                }
                else
                {
                    printf("\nError:Database already created or updated!");
                }
                break;
            }
            case 6:
            {
                printf("\nExiting the program...");
                exit_p(&f_head,hash_arr,28); // Free memory
                return 0;
            }
        }
    }
}

/* DOCUMENTATION
   NAME: Pasam Likitha 
   DESCRIPTION: Inverted Search 
   DATE: 13-11-2025
*/

#include "inverted.h"

int create_flag = 0;
int update_flag = 0;

int main(int argc, char *argv[])
{
    int flag2 = 1;          
    int opt, res;

    // hash table (array of pointers to main_node) 
    main_node *hash[SIZE];
    for (int i = 0; i < SIZE; i++)
    {
        hash[i] = NULL;
    }

    // heads for file linked lists 
    file_node *headf = NULL;       

    if (argc == 1)
    {
        printf("INFO: Please pass text files through command line.\n");
        printf("FORMAT: ./inv.out file1.txt file2.txt ...\n");
        return 0;
    }

    res = validation(argc, argv, &headf);
    if (res == SUCCESS)
    {
        printf("SUCCESS: Validation completed. Files added to linked list.\n");
        display_file_list(headf);
    }
    else
    {
        printf("ERROR: Validation failed. Exiting program.\n");
        return 0;
    }

    while (1)
    {
        printf("\n====================================\n");
        printf("      🔍 INVERTED INDEX MENU       \n");
        printf("====================================\n");
        printf(" 1. Create Database\n");
        printf(" 2. Display Database\n");
        printf(" 3. Search Database\n");
        printf(" 4. Update Database\n");
        printf(" 5. Save Database\n");
        printf(" 6. Exit\n");
        printf("====================================\n");
        printf("Enter your choice: ");

        scanf("%d", &opt);
        switch (opt)
        {
            //CREATE DATABASE 
            case 1:
            {
                if (create_flag == 1)
                {
                    printf("ERROR: Database already created. You cannot create it again.\n");
                    break;
                }

                /* create index from headf into hash[] */
                res = create(hash, headf);
                if (res == SUCCESS)
                {
                    printf("SUCCESS: Database created successfully.\n");
                    create_flag = 1;
                }
                else
                {
                    printf("FAILURE: Database creation failed.\n");
                }
                break;
            }

            //DISPLAY DATABASE 
            case 2:
            {
                res = display(hash);
                if (res == SUCCESS)
                    printf("SUCCESS: Database displayed successfully.\n");
                else
                    printf("FAILURE: Database display failed.\n");
                break;
            }

            //SEARCH DATABASE 
            case 3:
            {
                res = search(hash);
                if (res == SUCCESS)
                    printf("SUCCESS: Search completed.\n");
                else
                    printf("FAILURE: Search failed or word not found.\n");
                break;
            }

            //UPDATE DATABASE 
            case 4:
            {
                if (create_flag == 1)
                {
                    printf("ERROR: You cannot update database after creating it.\n");
                    break;
                }

                char fname[100];
                printf("Enter saved DataBase filename: ");
                scanf("%s", fname);

                printf("\nNewly Added Files:\n");
                res = update(&headf, hash, fname);
                if (res == SUCCESS)
                {
                    printf("SUCCESS: Updated database successfully.\n");
                    update_flag = 1;
                    flag2 = 0;
                }
                else
                {
                    printf("FAILURE: Database update failed.\n");
                }
                break;
            }

            //SAVE DATABASE 
            case 5:
            {
                res = save(hash);
                if (res == SUCCESS)
                    printf("INFO: Database saved successfully.\n");
                else
                    printf("ERROR: Database not saved successfully.\n");
                break;
            }

            //EXIT 
            case 6:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("ERROR: Invalid option!!\n");
                break;
        } 
    } 

    return 0;
}

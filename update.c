#include "inverted.h"

int update(file_node **headf, main_node *hash[SIZE], char *fname)
{
    FILE *fp = fopen(fname,"r");
    if(fp==NULL)
    {
        printf("ERROR: Cannot open DB file %s\n", fname);
        return FAILURE;
    }

    // Read saved filenames
    file_node *db_files = NULL; 
    file_node *last = NULL;
    char line[200];

    while (fgets(line, sizeof(line), fp))
    {
        line[strcspn(line,"\n")] = '\0';

        if (line[0]!='#'||line[strlen(line)-1]!='#')
            continue;

        line[strlen(line)-1] = '\0';
        char *p = line + 1;

        int token_count = 0;
        int file_count = 0;
        char *token = strtok(p,";");

        while (token!=NULL)
        {
            if(token_count==2) 
            {
                file_count=atoi(token);

                for(int i=0;i<file_count;i++)
                {
                    char *fname_token = strtok(NULL, ";");
                    char *cnt_token = strtok(NULL, ";");

                    if (!fname_token)
                    { 
                        break;
                    }
                    file_node *temp = db_files;
                    int found = 0;
                    while(temp!=NULL)
                    {
                        if(strcmp(temp->f_name, fname_token) == 0)
                        {
                            found = 1;
                            break;
                        }
                        temp = temp->link;
                    }

                    if(!found)
                    {
                        file_node *new = malloc(sizeof(file_node));
                        strcpy(new->f_name, fname_token);
                        new->link = NULL;

                        if(!db_files) 
                        db_files = new;
                        else 
                        last->link = new;

                        last = new;
                    }
                }
                break;
            }
            token =strtok(NULL, ";");
            token_count++;
        }
    }
    fclose(fp);

    // Compare with input file list
    file_node *current=*headf;
    int new_added = 0;

    while(current!=NULL)
    {
        int exists = 0;
        file_node *temp = db_files;
        while (temp!=NULL)
        {
            if (strcmp(temp->f_name,current->f_name) == 0)
            {
                exists = 1;
                break;
            }
            temp=temp->link;
        }

        if(!exists)   // if new file found
        {
            new_added = 1;
            printf("INFO: New file found: %s\n", current->f_name);

            if(create(hash, current))
            {
                printf("SUCCESS: Added '%s'\n",current->f_name);
                printf("%s -> NULL\n", current->f_name);
            }
            else
            {
                printf("ERROR: Adding %s failed\n",current->f_name);
            }
        }
        current=current->link;
    }

    if(!new_added)
        printf("No new files. Database already up-to-date.\n");

    return SUCCESS;
}
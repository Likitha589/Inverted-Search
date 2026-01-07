#include "inverted.h"

//hash function to find key 
int hash_func(char *word)
{
    char ch=tolower(word[0]);
    if(ch>='a'&&ch<='z')
    {
        return ch-'a';
    }
    else 
    return 26;
}

//insert words into hash table
int insert_word(main_node *hash[],char *word,char *filename)
{
    if(word==NULL||filename==NULL||word[0]=='\0')
    return FAILURE;

    int key=hash_func(word);
    main_node *mtemp=hash[key];
    while(mtemp!=NULL)
    {
        if(strcmp(mtemp->word,word)==0)
        {
            sub_node *stemp=mtemp->slink;
            while(stemp!=NULL)
            {
                if(strcmp(stemp->file_name,filename)==0)
                {
                    stemp->word_count++;
                    return SUCCESS;
                }
                stemp=stemp->slink;
            }
            sub_node *new=malloc(sizeof(sub_node));
            if(new==NULL)
            return FAILURE;

            strcpy(new->file_name,filename);
            new->word_count=1;
            new->slink=mtemp->slink;
            mtemp->slink=new;
            mtemp->file_count++;

            return SUCCESS;
        }
        mtemp=mtemp->mlink;
    }

    //if word not found create a new main node 
    main_node *new_main=malloc(sizeof(main_node));
    if(new_main==NULL)
    return FAILURE;
    strcpy(new_main->word,word);
    new_main->file_count=1;
    new_main->mlink=NULL;
    
    //create sub node for this file
    sub_node *new_sub=malloc(sizeof(sub_node));
    if(new_sub==NULL)
    {
        free(new_main);
        return FAILURE;
    }

    strcpy(new_sub->file_name,filename);
    new_sub->word_count=1;
    new_sub->slink=NULL;
    new_main->slink=new_sub;

    //insert at head of hash table index
    new_main->mlink=hash[key];
    hash[key]=new_main;
    return SUCCESS;
}

int create(main_node *hash[],file_node *headf)
{
    if (create_flag == 1)
    {
        printf("Info: Database already created, cannot create again\n");
        return FAILURE;
    }

    if(headf==NULL)
    {
        printf("ERROR: No files present\n");
        return FAILURE;
    }
    file_node *tempf=headf;
    FILE *fptr;
    char word[50];
    while(tempf)
    {
        fptr=fopen(tempf->f_name,"r");
        if(fptr==NULL)
        {
            printf("ERROR: Cannot open file\n");
            tempf=tempf->link;
            continue;
        }
        printf("INFO: Creating DATABASE for %s\n",tempf->f_name);
        while(fscanf(fptr,"%s",word)!=EOF)
        {
            if(isalpha(word[0]))
            {
                    
            word[0]=tolower(word[0]);
            insert_word(hash,word,tempf->f_name);
            }
        }
        fclose(fptr);
        tempf=tempf->link;
    }
    create_flag = 1; 
    update_flag = 0;  
    return SUCCESS;
}
#include "inverted.h"

int save(main_node *hash[])
{
    char filename[50];
    printf("Enter the filename to save: ");
    scanf("%s",filename);
    FILE *fptr=fopen(filename,"w");
    if(fptr==NULL)
    {
        printf("ERROR: File cant be opened\n");
        return FAILURE;
    }
    for(int i=0;i<SIZE;i++)
    {
        main_node *tempm=hash[i];
        while(tempm!=NULL)
        {
            fprintf(fptr,"#%d;%s;%d;",i,tempm->word,tempm->file_count);
            sub_node *temps=tempm->slink;
            while(temps!=NULL)
            {
                fprintf(fptr,"%s;%d#",temps->file_name,temps->word_count);
                temps=temps->slink;
            }
            fprintf(fptr,"\n");
            tempm=tempm->mlink;
        }
    }
    fclose(fptr);
    printf("INFO: Database saved successfully into %s\n",filename);
    return SUCCESS;
}
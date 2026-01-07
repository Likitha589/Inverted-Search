#include "inverted.h"
int search(main_node *hash[])
{
    char word[50];
    printf("Enter the word to search: ");
    scanf("%s",word);
    int key=hash_func(word);
    main_node *tempm=hash[key];
    while(tempm!=NULL)
    {
        if(strcasecmp(tempm->word,word)==0)
        {
            printf("Word '%s' present in %d files: \n",tempm->word,tempm->file_count);
            sub_node *temps=tempm->slink;
            while(temps!=NULL)
            {
                printf("In file %s %d times\n",temps->file_name,temps->word_count);
                temps=temps->slink;
            }
            return SUCCESS;
        }
        tempm=tempm->mlink;
    }
    printf("Word '%s' not found in database\n",word);
    return FAILURE;
}
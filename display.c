#include "inverted.h"

int display(main_node *hash[])
{
    int flag=0;

    printf("\nIndex| Word      | File Count | File Details (Word Count)\n");
    printf("------------------------------------------------------------\n");

    for(int i=0;i<SIZE;i++)
    {
        main_node *mtemp = hash[i];
        if(mtemp == NULL)
            continue;

        while(mtemp != NULL)
        {
            flag = 1;
            //prepare word with original case logic
            char print_word[50];
            strcpy(print_word, mtemp->word);

            int if_upper=0;

            //check uppercase after first char
            for(int j = 1; print_word[j]; j++)
            {
                if (isupper(print_word[j]))
                {
                    if_upper = 1;
                    break;
                }
            }

            //transform word for display
            if(if_upper==1)
            {
                for (int j = 0;print_word[j]; j++)
                    print_word[j] = toupper(print_word[j]);
            }
            else
            {
                for (int j = 0;print_word[j]; j++)
                    print_word[j]=tolower(print_word[j]);
            }

            //print header info
            printf("[%2d] | %-10s | %d file/s | ",i,print_word,mtemp->file_count);

            //print subnode (file list)
            sub_node *stemp = mtemp->slink;
            while (stemp)
            {
                printf("%s (%d) ", stemp->file_name, stemp->word_count);
                stemp = stemp->slink;
            }
            printf("\n");

            mtemp = mtemp->mlink;
        }
    }

    if (flag == 0)
    {
        printf("INFO: Database is empty!!\n");
        return FAILURE;
    }

    printf("------------------------------------------------------------\n");
    return SUCCESS;
}

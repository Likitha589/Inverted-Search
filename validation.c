#include "inverted.h"

int validation(int argc, char *argv[],file_node **headf)
{
    if(argc<2)
    {
        printf("ERROR: Not enough arguments\n");
        printf("FORMAT: ./a.out f1.txt f2.txt\n");
        return 0;
    }

    file_node *temp=NULL;
    file_node *new=NULL;
    FILE *fptr;

    for(int i=1;i<argc;i++)
    {
        //.txt extension validation
        char *str=strchr(argv[i],'.');
        if(str== NULL||strcmp(str,".txt")!= 0)
        {
            printf("ERROR: File '%s' is not a .txt file.\n", argv[i]);
            continue;
        }

        //Duplicate file validation
        int flag=0;
        temp=*headf;
        while(temp!=NULL)
        {
            if(strcmp(temp->f_name,argv[i])==0)
            {
                printf("ERROR: Duplicate '%s' file found\n",argv[i]);
                flag=1;
                break;
            }
            temp=temp->link;
        }
        if(flag)
        continue;

        //File present or not validation
        fptr=fopen(argv[i],"r");
        if(fptr==NULL)
        {
            printf("ERROR: File doesnot exist\n");
            continue;
        }

        //File empty or not validation
        fseek(fptr,0,SEEK_END);
        long size=ftell(fptr);
        fclose(fptr);
        if(size==0)
        {
            printf("ERROR: File is empty\n");
            continue;
        }

        //If all errors failed : create new node for valid file name
        new=malloc(sizeof(file_node));
        if(new==NULL)
        {
            printf("ERROR: Node creation failed\n");
            return FAILURE;
        }

        //Update links of new node
        strcpy(new->f_name,argv[i]);
        new->link=NULL;

        //Store the valid file name in a file SLL
        if(*headf==NULL)
        {
            //Insert FIRST
            *headf=new;
        }
        else
        {
            //Insert LAST
            temp=*headf;
            while(temp->link!=NULL)
            {
            temp=temp->link;
            }
            temp->link=new;
        }
    }

    //if all validations failed return FAILURE
    if(*headf==NULL)
    {
        printf("ERROR: No valid files found\n");
        return FAILURE;
    }

    //else return SUCCESS
    return SUCCESS;
}

int display_file_list(file_node *head)
{
    if (head == NULL)
    {
        printf("File list is empty\n");
        return FAILURE;
    }

    printf("\nFile Linked List:\n");
    file_node *temp = head;
    while (temp)
    {
        printf("%s", temp->f_name);
        if (temp->link)
            printf(" -> ");
        temp = temp->link;
    }
    printf("\n");
    return SUCCESS;
}
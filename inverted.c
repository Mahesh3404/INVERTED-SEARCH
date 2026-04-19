#include "inverted.h"

/* Function definitions */
int check_duplicates(F_node *head, char *f_name)
{
    F_node *temp=head;
    while(temp)
    {
        if(strcmp(temp->f_name, f_name)==0)
        {
            return SUCCESS;
        }
        temp=temp->link;
    }
    return FAILURE;
}

int insert_last(F_node **head, char *f_name)
{
    F_node *new=malloc(sizeof(F_node));
    if(new==NULL)
    {
        printf("Memory allocation failed\n");
        return FAILURE;
    }
    strcpy(new->f_name, f_name);
    new->link=NULL;
    if(*head==NULL)
    {
        *head=new;
        return SUCCESS;
    }
    F_node *temp=*head;
    while(temp->link!=NULL)
    {
        temp=temp->link;
    }
    temp->link=new;
    return SUCCESS;
}

int print_filenames(F_node *head)
{
    if(head == NULL)
    {
        printf("No files found in database\n");
        return FAILURE;
    }
    while(head)
    {
        printf("%s\n", head->f_name);
        head=head->link;
    }
    return SUCCESS;
}

void validate_files(char *argv[], F_node **head)
{
    for(int i=1; argv[i] != NULL; i++)
    {
        char *ptr = strchr(argv[i], '.');
        if(ptr==NULL)
        {
            printf("ERROR %s :File name must have (.txt) extension\n",argv[i]);
            continue;
        }
        else if(strcmp(ptr, ".txt") != 0)
        {
            printf("ERROR %s :File name should consists of .txt extension\n",argv[i]);
            continue;
        }
        FILE *fptr=fopen(argv[i], "r");
        if(fptr==NULL)
        {
            printf("ERROR : File '%s' not found\n", argv[i]);
            continue;
        }
        fseek(fptr, 0, SEEK_END);
        if(ftell(fptr)==0)
        {
            printf("ERROR : File '%s' is empty\n", argv[i]);
            fclose(fptr);
            continue;
        }
        fclose(fptr);
    
        if(check_duplicates(*head, argv[i])==SUCCESS)
        {
            printf("ERROR : Duplicate file name '%s' found in the command line\n", argv[i]);
            print_filenames(*head);
            exit(0);
        }

        insert_last(head, argv[i]);
    }
    if(*head==NULL)
    {
        printf("ERROR : There are no valid files. Unable to create database\n");
        print_filenames(*head);
        exit(0);
    }
    print_filenames(*head);

}


int get_index(char *word)
{
    if(word[0]>='a' && word[0]<='z')
    {
        return word[0]-'a';
    }
    else if(word[0]>='A' && word[0]<='Z')
    {
        return word[0]-'A';
    }
    else
    {
        return 26;
    }
}


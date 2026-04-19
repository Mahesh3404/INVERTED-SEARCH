#include "inverted.h"

int update_database(M_node *HT[], F_node **head)
{ 
    char filename[30];
    printf("Enter the filename to update: ");
    if(scanf("%s", filename)!= 1)
    {
        printf("ERROR : Invalid filename\n");
        return FAILURE;
    }
    if(strstr(filename, ".txt")==NULL)
    {
        printf("ERROR : File '%s' is not a .txt file\n", filename);
        return FAILURE;
    }
    FILE *fptr=fopen(filename, "r");
    if(fptr==NULL)
    {
        printf("ERROR : File '%s' not found\n", filename);
        return FAILURE;
    }
    fseek(fptr, 0, SEEK_END);
    if(ftell(fptr)==0)
    {
        printf("ERROR : File '%s' is empty\n", filename);
        fclose(fptr);
        return FAILURE;
    }
    fclose(fptr);
    if(check_duplicates(*head, filename)==SUCCESS)
    {
        printf("ERROR : File '%s' is already present in the database\n", filename);
        return FAILURE;
    }
    insert_last(head, filename);
    F_node *temp = *head;
    while(temp->link != NULL)
    {
        temp=temp->link;
    }
    create_database(HT, temp);
    return SUCCESS;

}
#include "inverted.h"

void save_database(M_node *HT[])
{
    char filename[100];
    printf("Enter the filename to save the database(with '.txt'): ");
    scanf("%s", filename);
    
    char *ext=strchr(filename, '.');
    if(ext==NULL)
    {
        printf("ERROR : file name must have (.txt) extension\n");
        return;
    }
    if(strcmp(ext, ".txt") != 0)
    {
        printf("ERROR : file name should consists of .txt extension\n");
        return;
    }
    FILE *fptr;
    fptr=fopen(filename, "w");
    if(fptr == NULL)
    {
        printf("ERROR : file is not opened\n");
        return;
    }
    for(int i=0; i<27; i++)
    {
        if(HT[i] != NULL)
        {
            fprintf(fptr, "#%d\n", i);
            M_node *traverse=HT[i];
            while(traverse != NULL)
            {
                fprintf(fptr, "#%d;%s %d\n",i, traverse->word, traverse->file_count);
                S_node *straverse=traverse->sub_link;
                while(straverse != NULL)
                {
                    fprintf(fptr, "%s %d\n", straverse->filename, straverse->word_count);
                    straverse=straverse->sub_link;
                }
                fprintf(fptr,"#\n");
                traverse=traverse->main_link;
            }
        }
    }
    fclose(fptr);
    printf("Database saved successfully in %s\n", filename);
}   

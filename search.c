#include "inverted.h"

void search_database(M_node *HT[])
{
    char word[20];
    printf("Enter the word to search: ");
    scanf("%s", word);
    int index=get_index(word);
    if(HT[index]==NULL)
    {
        printf("Word %s not found in the database\n", word);
        return;
    }
    M_node *traverse=HT[index];
    while(traverse != NULL)
    {
        if(strcmp(traverse->word, word) == 0)
        {
            printf("Word %s is present in the database\n", traverse->word);
            printf("Word appears in %d files\n", traverse->file_count);
            printf("\n");
            S_node *straverse=traverse->sub_link;
            while(straverse != NULL)
            {
                printf("%s : %d times\n", straverse->filename, straverse->word_count);
                straverse=straverse->sub_link;
            }
            printf("\n");
            break;
        }
        traverse=traverse->main_link;
    }
    if(traverse == NULL)
    {
        printf("Word %s is not found in the database\n", word);
    }
}

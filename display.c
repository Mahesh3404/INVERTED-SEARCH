#include "inverted.h"

void display_database(M_node *HT[])
{
    int flag = 0;
    printf("########## INVERTED INDEX DATABASE ##########\n");
    printf("%-7s %-15s %-15s %-15s %-15s\n", "Index", "Word", "File Count", "Filename", "Word Count");
    for(int i=0;i<27;i++)
    {
        M_node *temp=HT[i];
        while(temp != NULL)
        {
            flag = 1;
            printf("%-7d %-15s %-15d ", i, temp->word, temp->file_count);
            S_node *sub_temp=temp->sub_link;
            while(sub_temp != NULL)
            {
                printf("%-15s %-15d ", sub_temp->filename, sub_temp->word_count);
                sub_temp=sub_temp->sub_link;
            }
            printf("\n");
            temp=temp->main_link;
        }
   }
   if(flag == 0)
   {
        printf("Database is empty\n");
   }
}

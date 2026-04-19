#include "inverted.h"

int create_nodes(M_node *HT[], int index,char *word,char *fname)
{
    M_node *m_node = malloc(sizeof(M_node));
    if(!m_node)
    {
        printf("ERROR : Memory not allocated in main node\n");
        return -1;
    }
    strcpy(m_node->word, word);
    m_node->file_count=1;
    m_node->main_link=NULL;
    S_node *s_node = malloc(sizeof(S_node));
    if(!s_node)
    {
        printf("ERROR : Memory not allocated in sub node\n");
        return -1;
    }
    strcpy(s_node->filename, fname);
    s_node->word_count=1;
    s_node->sub_link=NULL;

    m_node->sub_link=s_node;
    if(HT[index] == NULL)
    {
        HT[index]=m_node;
    }
    else
    {
        M_node *mtraverse=HT[index];
        while(mtraverse->main_link != NULL)
        {
            mtraverse=mtraverse->main_link;
        }
        mtraverse->main_link=m_node;
    }
    return 0;
}

void create_database(M_node *HT[], F_node *head)
{
    F_node *temp=head;
    while(temp != NULL)
    {
        FILE *fptr=fopen(temp->f_name, "r");
        if(fptr == NULL)
        {
            printf("ERROR :file is not opened\n");
            return;
        }
        char word[100];
        while(fscanf(fptr, "%s", word)!=EOF)
        {
            int index=get_index(word);
            if(HT[index] == NULL)
            {
                create_nodes(HT, index,word, temp->f_name);
            }
            else
            {
                M_node *mtraverse=HT[index];
                while(mtraverse != NULL)
                {
                    if(strcmp(mtraverse->word, word) != 0)
                    {
                        create_nodes(HT, index, word, temp->f_name);
                        break;
                    }
                    else
                    {
                        if(strcmp(mtraverse->sub_link->filename, temp->f_name) == 0)
                        {
                            mtraverse->sub_link->word_count++;
                        }
                        else
                        {
                            S_node *s_node = malloc(sizeof(S_node));
                            if(!s_node)
                            {
                                printf("ERROR : Memory not allocated in sub node\n");
                                return;
                            }
                            strcpy(s_node->filename, temp->f_name);
                            s_node->word_count=1;
                            s_node->sub_link=NULL;

                            S_node *straverse=mtraverse->sub_link;
                            while(straverse->sub_link != NULL)
                            {
                                straverse=straverse->sub_link;
                            }
                            straverse->sub_link=s_node;
                            mtraverse->file_count++;
                        }
                    }
                    mtraverse=mtraverse->main_link;
                }
            }
        }
        fclose(fptr);
        temp=temp->link;
    }
    printf("Successfully created the database\n");
}

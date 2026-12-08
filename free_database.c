#include <stdlib.h>
#include "inverted_search.h"

void free_database(HashTable table[], FileNode **file_head)
{
    int i;

    for (i = 0; i < HASH_SIZE; i++)
    {
        MainNode *main = table[i].link;

        while (main)
        {
            SubNode *sub = main->sub_link;

            while (sub)
            {
                SubNode *temp = sub;
                sub = sub->link;
                free(temp);
            }

            MainNode *temp = main;
            main = main->main_link;
            free(temp);
        }

        table[i].link = NULL;
    }

    while (*file_head)
    {
        FileNode *temp = *file_head;
        *file_head = (*file_head)->link;
        free(temp);
    }
}
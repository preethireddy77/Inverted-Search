#include <stdio.h>
#include "inverted_search.h"

void display_database(const HashTable table[])
{
    int i, found = 0;

    printf("\n%-10s %-20s %-12s %-20s %-12s\n",
           "Index", "Word", "File Count", "File Name", "Word Count");

    for (i = 0; i < HASH_SIZE; i++)
    {
        MainNode *main = table[i].link;

        while (main)
        {
            SubNode *sub = main->sub_link;
            int first = 1;

            while (sub)
            {
                if (first)
                {
                    printf("%-10d %-20s %-12d %-20s %-12d\n",
                           i, main->word, main->file_count,
                           sub->filename, sub->word_count);
                    first = 0;
                }
                else
                {
                    printf("%-10s %-20s %-12s %-20s %-12d\n",
                           "", "", "", sub->filename,
                           sub->word_count);
                }

                sub = sub->link;
                found = 1;
            }

            main = main->main_link;
        }
    }

    if (!found)
        printf("Database is empty.\n");
}
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "inverted_search.h"

void search_database(const HashTable table[])
{
    char word[WORD_LEN];
    int i, j = 0;

    printf("Enter the word to search: ");
    scanf("%63s", word);

    for (i = 0; word[i] != '\0'; i++)
    {
        if (isalpha((unsigned char)word[i]))
            word[j++] = tolower((unsigned char)word[i]);
    }

    word[j] = '\0';

    if (word[0] == '\0')
    {
        printf("Invalid word.\n");
        return;
    }

    int index = word[0] - 'a';

    MainNode *main = table[index].link;

    while (main)
    {
        if (strcmp(main->word, word) == 0)
        {
            printf("\nWord found: %s\n", main->word);
            printf("File count: %d\n", main->file_count);

            SubNode *sub = main->sub_link;

            while (sub)
            {
                printf("%s : %d\n",
                       sub->filename, sub->word_count);

                sub = sub->link;
            }

            return;
        }

        main = main->main_link;
    }

    printf("Word not found.\n");
}
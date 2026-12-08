
#include <stdio.h>
#include "inverted_search.h"

void save_database(const HashTable table[])
{
    char filename[FILE_LEN];

    printf("Enter backup file name: ");
    scanf("%255s", filename);

    FILE *fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Unable to create backup file.\n");
        return;
    }

    fprintf(fp, "# Index no ;\n");
    fprintf(fp, "Word ; file_count ; file_name ; word_count #\n");

    int i, records = 0;

    for (i = 0; i < HASH_SIZE; i++)
    {
        MainNode *main = table[i].link;

        if (main == NULL)
            continue;

        fprintf(fp, "\n# %d ;\n", i);

        while (main)
        {
            fprintf(fp, "%s ; %d ;",
                    main->word, main->file_count);

            SubNode *sub = main->sub_link;

            while (sub)
            {
                fprintf(fp, " %s ; %d",
                        sub->filename, sub->word_count);

                if (sub->link != NULL)
                    fprintf(fp, " ;");

                sub = sub->link;
            }

            fprintf(fp, " #\n");

            main = main->main_link;
            records++;
        }
    }

    fclose(fp);

    printf("Database saved successfully.\n");
    printf("Total records saved: %d\n", records);
}


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "inverted_search.h"

static char *trim(char *str)
{
    while (isspace((unsigned char)*str))
        str++;

    char *end = str + strlen(str);

    while (end > str && isspace((unsigned char)end[-1]))
        end--;

    *end = '\0';
    return str;
}

static int valid_count(char *str, int *value)
{
    char *end;
    long num = strtol(str, &end, 10);

    while (isspace((unsigned char)*end))
        end++;

    if (*str == '\0' || *end != '\0' || num <= 0)
        return 0;

    *value = (int)num;
    return 1;
}

static int insert_record(HashTable table[],
                         char *word,
                         char *filename,
                         int count)
{
    int index = word[0] - 'a';

    if (index < 0 || index >= HASH_SIZE)
        return 0;

    MainNode *main = table[index].link;

    while (main)
    {
        if (strcmp(main->word, word) == 0)
            break;

        main = main->main_link;
    }

    if (main == NULL)
    {
        main = calloc(1, sizeof(MainNode));

        if (main == NULL)
            return 0;

        strcpy(main->word, word);

        MainNode **temp = &table[index].link;

        while (*temp && strcmp((*temp)->word, word) < 0)
            temp = &(*temp)->main_link;

        main->main_link = *temp;
        *temp = main;
    }

    SubNode *sub = main->sub_link;

    while (sub)
    {
        if (strcmp(sub->filename, filename) == 0)
        {
            sub->word_count += count;
            return 1;
        }

        sub = sub->link;
    }

    sub = calloc(1, sizeof(SubNode));

    if (sub == NULL)
        return 0;

    strcpy(sub->filename, filename);
    sub->word_count = count;

    sub->link = main->sub_link;
    main->sub_link = sub;

    main->file_count++;

    return 1;
}

void update_database(HashTable table[], FileNode **file_head)
{
    char filename[FILE_LEN];
    char line[4096];

    int records = 0;
    int invalid = 0;

    printf("Enter backup file name: ");
    scanf("%255s", filename);

    FILE *fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Unable to open backup file.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        char *p = trim(line);

        if (*p == '\0' || *p == '#')
            continue;

        if (strncmp(p, "Word", 4) == 0)
            continue;

        char *hash = strchr(p, '#');

        if (hash == NULL)
        {
            invalid = 1;
            break;
        }

        *hash = '\0';

        char *word = strtok(p, ";");
        char *file_count_text = strtok(NULL, ";");

        if (word == NULL || file_count_text == NULL)
        {
            invalid = 1;
            break;
        }

        word = trim(word);
        file_count_text = trim(file_count_text);

        if (*word == '\0' || strlen(word) >= WORD_LEN)
        {
            invalid = 1;
            break;
        }

        for (int i = 0; word[i]; i++)
        {
            if (!isalpha((unsigned char)word[i]))
            {
                invalid = 1;
                break;
            }

            word[i] = tolower((unsigned char)word[i]);
        }

        if (invalid)
            break;

        int file_count;

        if (!valid_count(file_count_text, &file_count))
        {
            invalid = 1;
            break;
        }

        int loaded = 0;

        for (int i = 0; i < file_count; i++)
        {
            char *file = strtok(NULL, ";");
            char *count_text = strtok(NULL, ";");

            if (file == NULL || count_text == NULL)
            {
                invalid = 1;
                break;
            }

            file = trim(file);
            count_text = trim(count_text);

            int count;

            if (*file == '\0' ||
                strlen(file) >= FILE_LEN ||
                !valid_count(count_text, &count))
            {
                invalid = 1;
                break;
            }

            if (!insert_record(table, word, file, count))
            {
                invalid = 1;
                break;
            }

            loaded = 1;
        }

        if (invalid)
            break;

        if (loaded)
            records++;
    }

    fclose(fp);

    if (invalid)
    {
        printf("Invalid backup record.\n");
    }
    else if (records > 0)
    {
        printf("Database updated successfully.\n");
        printf("Records loaded: %d\n", records);
    }
    else
    {
        printf("No new records found in backup file.\n");
    }
}

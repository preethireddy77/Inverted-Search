#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "inverted_search.h"

static int hash_function(char *word)
{
    if (isalpha((unsigned char)word[0]))
        return tolower((unsigned char)word[0]) - 'a';

    return 26;
}

static void normalize_word(char *word)
{
    int i, j = 0;

    for (i = 0; word[i] != '\0'; i++)
    {
        if (isalpha((unsigned char)word[i]))
            word[j++] = tolower((unsigned char)word[i]);
    }

    word[j] = '\0';
}

static int valid_txt_name(char *filename)
{
    int len = strlen(filename);

    if (len < 5)
        return 0;

    return strcmp(filename + len - 4, ".txt") == 0;
}

static int file_list_contains(FileNode *head, char *filename)
{
    while (head)
    {
        if (strcmp(head->filename, filename) == 0)
            return 1;

        head = head->link;
    }

    return 0;
}

int add_filename(FileNode **head, const char *filename)
{
    FileNode *new = malloc(sizeof(FileNode));

    if (new == NULL)
        return 0;

    strcpy(new->filename, filename);
    new->link = NULL;

    if (*head == NULL)
    {
        *head = new;
        return 1;
    }

    FileNode *temp = *head;

    while (temp->link)
        temp = temp->link;

    temp->link = new;

    return 1;
}

static MainNode *find_word(HashTable table[], char *word)
{
    int index = hash_function(word);
    MainNode *temp = table[index].link;

    while (temp)
    {
        if (strcmp(temp->word, word) == 0)
            return temp;

        temp = temp->main_link;
    }

    return NULL;
}

static int insert_word(HashTable table[], char *word,
                       char *filename)
{
    int index = hash_function(word);
    MainNode *main = find_word(table, word);

    if (main)
    {
        SubNode *sub = main->sub_link;

        while (sub)
        {
            if (strcmp(sub->filename, filename) == 0)
            {
                sub->word_count++;
                return 1;
            }

            sub = sub->link;
        }
    }
    else
    {
        main = calloc(1, sizeof(MainNode));

        if (main == NULL)
            return 0;

        strcpy(main->word, word);

        MainNode **link = &table[index].link;

        while (*link && strcmp((*link)->word, word) < 0)
            link = &(*link)->main_link;

        main->main_link = *link;
        *link = main;
    }

    SubNode *sub = calloc(1, sizeof(SubNode));

    if (sub == NULL)
        return 0;

    strcpy(sub->filename, filename);
    sub->word_count = 1;

    sub->link = main->sub_link;
    main->sub_link = sub;

    main->file_count++;

    return 1;
}

static int index_file(HashTable table[], char *filename)
{
    FILE *fp = fopen(filename, "r");
    char word[WORD_LEN];

    if (fp == NULL)
    {
        printf("Unable to open file: %s\n", filename);
        return 0;
    }

    int inserted = 0;

    while (fscanf(fp, "%63s", word) == 1)
    {
        normalize_word(word);

        if (word[0] == '\0')
            continue;

        if (!insert_word(table, word, filename))
        {
            printf("Memory allocation failed.\n");
            fclose(fp);
            return 0;
        }

        inserted++;
    }

    fclose(fp);

    if (inserted == 0)
    {
        printf("File is empty or has no valid words: %s\n", filename);
        return 0;
    }

    return 1;
}

void init_database(HashTable table[])
{
    int i;

    for (i = 0; i < HASH_SIZE; i++)
    {
        table[i].index = i;
        table[i].link = NULL;
    }
}

void create_database(HashTable table[], FileNode **file_head)
{
    int n, i;
    char filename[FILE_LEN];

    printf("Enter number of files: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Invalid number of files.\n");
        return;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter file name: ");
        scanf("%255s", filename);

        if (!valid_txt_name(filename))
        {
            printf("Invalid file extension. Use .txt\n");
            continue;
        }

        if (file_list_contains(*file_head, filename))
        {
            printf("File already exists: %s\n", filename);
            continue;
        }

        if (index_file(table, filename))
        {
            if (add_filename(file_head, filename))
                printf("File added successfully: %s\n", filename);
            else
                printf("Memory allocation failed.\n");
        }
    }
}
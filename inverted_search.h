#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#define HASH_SIZE 27
#define WORD_LEN 64
#define FILE_LEN 256

typedef struct file_node
{
    char filename[FILE_LEN];
    struct file_node *link;
} FileNode;

typedef struct hash_table
{
    int index;
    struct main_node *link;
} HashTable;

typedef struct main_node
{
    int file_count;
    char word[WORD_LEN];
    struct sub_node *sub_link;
    struct main_node *main_link;
} MainNode;

typedef struct sub_node
{
    int word_count;
    char filename[FILE_LEN];
    struct sub_node *link;
} SubNode;

void init_database(HashTable table[]);
int add_filename(FileNode **head, const char *filename);
void create_database(HashTable table[], FileNode **file_head);
void display_database(const HashTable table[]);
void search_database(const HashTable table[]);
void save_database(const HashTable table[]);
void update_database(HashTable table[], FileNode **file_head);
void free_database(HashTable table[], FileNode **file_head);

#endif
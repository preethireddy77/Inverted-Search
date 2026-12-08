/****************Documentation****************/
/*Name: Guggulla Sai Preethi
  Project Name: Inverted Search
  Date: 06/11/2026
  Batch: 26012A (26012_102)
  Description: Implementation of Inverted Search
*/
#include <stdio.h>
#include "inverted_search.h"

int main(void)
{
    HashTable table[HASH_SIZE];
    FileNode *file_head = NULL;
    int choice;

    init_database(table);

    while (1)
    {
        printf("\n========== INVERTED SEARCH ==========\n");
        printf("1. Create DATABASE\n");
        printf("2. Display Database\n");
        printf("3. Update DATABASE\n");
        printf("4. Search\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input.\n");
            break;
        }

        switch (choice)
        {
            case 1:
                create_database(table, &file_head);
                break;

            case 2:
                display_database(table);
                break;

            case 3:
                update_database(table, &file_head);
                break;

            case 4:
                search_database(table);
                break;

            case 5:
                save_database(table);
                break;

            case 6:
                free_database(table, &file_head);
                printf("Memory released. Exiting.\n");
                return 0;

            default:
                printf("Invalid choice. Select 1 to 6.\n");
        }
    }

    free_database(table, &file_head);
    return 0;
}
#include <stdio.h>
#include <string.h>
#include <strings.h>

#define MAX_BOOKS 100
#define TITLE_LEN 100
#define AUTHOR_LEN 100

typedef struct
{
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int quantity;
} Book;

extern Book books[MAX_BOOKS];
extern int book_count;

void searchBook()
{
    int choice, id, found = 0;
    char name[100];

    printf("\n1. Search by ID");
    printf("\n2. Search by Title");
    printf("\n3. Search by Author");
    printf("\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("Enter Book ID: ");
        scanf("%d", &id);
    }
    else if (choice == 2 || choice == 3)
    {
        printf("Enter name: ");
        scanf(" %99[^\n]", name);
    }
    else
    {
        printf("Invalid choice!\n");
        return;
    }

    for (int i = 0; i < book_count; i++)
    {
        if ((choice == 1 && books[i].id == id) ||
            (choice == 2 && strcasestr(books[i].title, name)) ||
            (choice == 3 && strcasestr(books[i].author, name)))
        {
            printf("\nID: %d", books[i].id);
            printf("\nTitle: %s", books[i].title);
            printf("\nAuthor: %s", books[i].author);
            printf("\nQuantity: %d\n", books[i].quantity);

            found = 1;
        }
    }

    if (!found)
        printf("Book not found!\n");
}

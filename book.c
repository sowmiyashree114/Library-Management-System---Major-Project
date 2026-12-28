#include <stdio.h>
#include <string.h>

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

void addBook()
{
    if (book_count >= MAX_BOOKS)
    {
        printf("Book storage is full!\n");
        return;
    }

    Book b;

    printf("Enter Book ID: ");
    scanf("%d", &b.id);

    for (int i = 0; i < book_count; i++)
    {
        if (books[i].id == b.id)
        {
            printf("Book ID already exists!\n");
            return;
        }
    }

    printf("Enter Book Title: ");
    scanf(" %99[^\n]", b.title);

    printf("Enter Author Name: ");
    scanf(" %99[^\n]", b.author);

    printf("Enter Quantity: ");
    scanf("%d", &b.quantity);

    if (b.quantity < 0)
    {
        printf("Invalid quantity!\n");
        return;
    }

    books[book_count++] = b;

    printf("Book added successfully!\n");
}

void updateBook()
{
    int id, found = 0;

    printf("Enter Book ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < book_count; i++)
    {
        if (books[i].id == id)
        {
            printf("Enter New Title: ");
            scanf(" %99[^\n]", books[i].title);

            printf("Enter New Author: ");
            scanf(" %99[^\n]", books[i].author);

            printf("Enter New Quantity: ");
            scanf("%d", &books[i].quantity);

            if (books[i].quantity < 0)
            {
                printf("Invalid quantity!\n");
                return;
            }

            printf("Book updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book not found!\n");
}

void removeBook()
{
    int id, found = 0;

    printf("Enter Book ID to remove: ");
    scanf("%d", &id);

    for (int i = 0; i < book_count; i++)
    {
        if (books[i].id == id)
        {
            for (int j = i; j < book_count - 1; j++)
                books[j] = books[j + 1];

            book_count--;
            found = 1;

            printf("Book removed successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Book not found!\n");
}

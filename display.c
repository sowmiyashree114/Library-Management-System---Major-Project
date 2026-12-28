#include <stdio.h>
#include <time.h>

#define MAX_BOOKS 100
#define MAX_ISSUES 200
#define TITLE_LEN 100
#define AUTHOR_LEN 100
#define NAME_LEN 100

typedef struct
{
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int quantity;
} Book;

typedef struct
{
    int issue_id;
    int book_id;
    char user_name[NAME_LEN];
    time_t issue_date;
    time_t due_date;
    time_t return_date;
    int returned;
    float fine;
} Issue;

extern Book books[MAX_BOOKS];
extern Issue issues[MAX_ISSUES];
extern int book_count;
extern int issue_count;

void displayBooks()
{
    if (book_count == 0)
    {
        printf("No books available!\n");
        return;
    }

    printf("\n--- BOOK DETAILS ---\n");

    for (int i = 0; i < book_count; i++)
    {
        printf("\nBook ID: %d", books[i].id);
        printf("\nTitle: %s", books[i].title);
        printf("\nAuthor: %s", books[i].author);
        printf("\nQuantity: %d\n", books[i].quantity);
    }
}

void displayIssuedBooks()
{
    int found = 0;

    printf("\n--- ISSUED BOOK DETAILS ---\n");

    for (int i = 0; i < issue_count; i++)
    {
        if (!issues[i].returned)
        {
            printf("\nIssue ID: %d", issues[i].issue_id);
            printf("\nBook ID: %d", issues[i].book_id);
            printf("\nUser Name: %s", issues[i].user_name);
            printf("\nIssue Date: %s",
                   ctime(&issues[i].issue_date));
            printf("Due Date: %s",
                   ctime(&issues[i].due_date));

            found = 1;
        }
    }

    if (!found)
        printf("No books are currently issued!\n");
}

#include <stdio.h>
#include <string.h>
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

Book books[MAX_BOOKS];
Issue issues[MAX_ISSUES];

int book_count = 0;
int issue_count = 0;
int next_issue_id = 1;

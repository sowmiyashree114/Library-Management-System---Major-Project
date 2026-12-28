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

extern Book books[MAX_BOOKS];
extern Issue issues[MAX_ISSUES];

extern int book_count;
extern int issue_count;
extern int next_issue_id;

void issueBook()
{
    int id, found = 0;

    if (issue_count >= MAX_ISSUES)
    {
        printf("Issue record storage is full!\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &id);

    for (int i = 0; i < book_count; i++)
    {
        if (books[i].id == id)
        {
            if (books[i].quantity <= 0)
            {
                printf("Book is not available!\n");
                return;
            }

            Issue newIssue;

            newIssue.issue_id = next_issue_id++;
            newIssue.book_id = id;

            printf("Enter User Name: ");
            scanf(" %99[^\n]", newIssue.user_name);

            newIssue.issue_date = time(NULL);
            newIssue.due_date =
                newIssue.issue_date + (7 * 24 * 60 * 60);

            newIssue.return_date = 0;
            newIssue.returned = 0;
            newIssue.fine = 0;

            issues[issue_count++] = newIssue;
            books[i].quantity--;

            printf("\nBook issued successfully!\n");
            printf("Issue ID: %d\n", newIssue.issue_id);
            printf("Due Date: %s", ctime(&newIssue.due_date));

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book not found!\n");
}

void returnBook()
{
    int id, found = 0;

    printf("Enter Issue ID: ");
    scanf("%d", &id);

    for (int i = 0; i < issue_count; i++)
    {
        if (issues[i].issue_id == id &&
            !issues[i].returned)
        {
            time_t now = time(NULL);

            issues[i].return_date = now;
            issues[i].returned = 1;

            if (now > issues[i].due_date)
            {
                double lateDays =
                    difftime(now, issues[i].due_date) /
                    (24 * 60 * 60);

                int days = (int)lateDays;

                if (lateDays > days)
                    days++;

                issues[i].fine = days * 5.0;
            }

            for (int j = 0; j < book_count; j++)
            {
                if (books[j].id == issues[i].book_id)
                {
                    books[j].quantity++;
                    break;
                }
            }

            printf("\nBook returned successfully!\n");
            printf("Fine: Rs. %.2f\n", issues[i].fine);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Invalid Issue ID or book already returned!\n");
}

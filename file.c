#include <stdio.h>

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
    long issue_date;
    long due_date;
    long return_date;
    int returned;
    float fine;
} Issue;

extern Book books[MAX_BOOKS];
extern Issue issues[MAX_ISSUES];

extern int book_count;
extern int issue_count;
extern int next_issue_id;

void saveRecords()
{
    FILE *fp;

    fp = fopen("books.dat", "wb");

    if (fp == NULL)
    {
        printf("Unable to save books!\n");
        return;
    }

    fwrite(&book_count, sizeof(int), 1, fp);
    fwrite(books, sizeof(Book), book_count, fp);
    fclose(fp);

    fp = fopen("issues.dat", "wb");

    if (fp == NULL)
    {
        printf("Unable to save issue records!\n");
        return;
    }

    fwrite(&issue_count, sizeof(int), 1, fp);
    fwrite(&next_issue_id, sizeof(int), 1, fp);

    fwrite(issues, sizeof(Issue), issue_count, fp);
    fclose(fp);

    printf("Records saved successfully!\n");
}

void loadRecords()
{
    FILE *fp;

    fp = fopen("books.dat", "rb");

    if (fp != NULL)
    {
        if (fread(&book_count, sizeof(int), 1, fp) == 1 &&
            book_count >= 0 && book_count <= MAX_BOOKS)
        {
            fread(books, sizeof(Book), book_count, fp);
        }
        else
        {
            book_count = 0;
        }

        fclose(fp);
    }

    fp = fopen("issues.dat", "rb");

    if (fp != NULL)
    {
        if (fread(&issue_count, sizeof(int), 1, fp) == 1 &&
            issue_count >= 0 && issue_count <= MAX_ISSUES &&
            fread(&next_issue_id, sizeof(int), 1, fp) == 1)
        {
            fread(issues, sizeof(Issue), issue_count, fp);
        }
        else
        {
            issue_count = 0;
            next_issue_id = 1;
        }

        fclose(fp);
    }
}

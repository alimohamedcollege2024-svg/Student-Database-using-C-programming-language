/* SDB.c
   This is the real database. It keeps everything in two variables:

     db[]      - an array that holds up to MAX_STUDENTS students
     usedCount - how many of those slots are actually filled

   Every function below just reads or changes these two things. */

#include <stdio.h>
#include "STD.h"
#include "SDB.h"

static student db[MAX_STUDENTS];
static uint8   usedCount = 0;

/* Is the database full? Just compare usedCount to the max. */
bool SDB_IsFull()
{
    if (usedCount == MAX_STUDENTS)
        return true;
    else
        return false;
}

/* How many students are stored right now? */
uint8 SDB_GetUsedSize()
{
    return usedCount;
}

/* Does a student with this id already exist?
   We just walk through the filled part of the array and compare. */
bool SDB_IsIdExist(uint32 id)
{
    uint8 i;
    for (i = 0; i < usedCount; i++)
    {
        if (db[i].Student_ID == id)
            return true;   /* found it */
    }
    return false;   /* went through the whole list, not found */
}

/* Ask the user for one student's info and store it. */
bool SDB_AddEntry()
{
    if (SDB_IsFull())
    {
        printf("Database is full, cannot add.\n");
        return false;
    }

    uint32 id;
    printf("Enter Student ID: ");
    scanf("%u", &id);

    if (SDB_IsIdExist(id))
    {
        printf("This ID already exists.\n");
        return false;
    }

    /* We already know the ID is good, so store it in the next
       free slot (which is index 'usedCount') and keep asking
       for the rest of the fields. */
    db[usedCount].Student_ID = id;

    printf("Enter Student Year: ");
    scanf("%u", &db[usedCount].Student_year);
    printf("Enter Course1 ID: ");
    scanf("%u", &db[usedCount].Course1_ID);
    printf("Enter Course1 Grade: ");
    scanf("%u", &db[usedCount].Course1_grade);
    printf("Enter Course2 ID: ");
    scanf("%u", &db[usedCount].Course2_ID);
    printf("Enter Course2 Grade: ");
    scanf("%u", &db[usedCount].Course2_grade);
    printf("Enter Course3 ID: ");
    scanf("%u", &db[usedCount].Course3_ID);
    printf("Enter Course3 Grade: ");
    scanf("%u", &db[usedCount].Course3_grade);

    usedCount++;   /* one more slot is now filled */

    printf("Student added successfully.\n");
    return true;
}

/* Remove the student with the given id. */
void SDB_DeletEntry(uint32 id)
{
    uint8 i;
    uint8 foundAt = MAX_STUDENTS;   /* MAX_STUDENTS = "not found" marker */

    /* Step 1: find the student */
    for (i = 0; i < usedCount; i++)
    {
        if (db[i].Student_ID == id)
        {
            foundAt = i;
            break;
        }
    }

    if (foundAt == MAX_STUDENTS)
    {
        printf("Student ID not found.\n");
        return;
    }

    /* Step 2: move every student after it one step to the left,
       so there's no empty gap in the middle of the array. */
    for (i = foundAt; i < usedCount - 1; i++)
    {
        db[i] = db[i + 1];
    }

    usedCount--;   /* one less student now */
    printf("Student deleted successfully.\n");
}

/* Print one student's data, found by id. */
bool SDB_ReadEntry(uint32 id)
{
    uint8 i;
    for (i = 0; i < usedCount; i++)
    {
        if (db[i].Student_ID == id)
        {
            printf("Student ID   : %u\n", db[i].Student_ID);
            printf("Student Year : %u\n", db[i].Student_year);
            printf("Course1 ID/Grade: %u / %u\n", db[i].Course1_ID, db[i].Course1_grade);
            printf("Course2 ID/Grade: %u / %u\n", db[i].Course2_ID, db[i].Course2_grade);
            printf("Course3 ID/Grade: %u / %u\n", db[i].Course3_ID, db[i].Course3_grade);
            return true;
        }
    }
    return false;   /* not found */
}

/* Copy every stored ID into 'list', and say how many via 'count'. */
void SDB_GetList(uint8 *count, uint32 *list)
{
    uint8 i;
    for (i = 0; i < usedCount; i++)
    {
        list[i] = db[i].Student_ID;
    }
    *count = usedCount;
}

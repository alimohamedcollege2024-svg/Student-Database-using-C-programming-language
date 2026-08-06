/* SDBAPP.c
   This is the menu the user interacts with.
   SDB_APP() just keeps showing the menu until they type 0.
   SDB_action() looks at their choice and calls the matching
   function from SDB.c. */

#include <stdio.h>
#include "STD.h"
#include "SDB.h"

void SDB_APP()
{
    uint8 choice;

    while (1)   /* loop forever until we 'return' or 'break' out */
    {
        printf("\n----- MENU -----\n");
        printf("1. Add entry\n");
        printf("2. Get used size\n");
        printf("3. Read student data\n");
        printf("4. Get list of all IDs\n");
        printf("5. Check if ID exists\n");
        printf("6. Delete student\n");
        printf("7. Check if database is full\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%hhu", &choice);

        if (choice == 0)
        {
            /* This is a RUNTIME check (a normal if-statement), not a
               preprocessor directive — it looks at usedCount, which is
               only known while the program is running, so the
               preprocessor (which runs before that) can't check it. */
            if (SDB_GetUsedSize() < MIN_STUDENTS)
            {
                printf("Error: the database has only %u student(s), ", SDB_GetUsedSize());
                printf("but at least %u are required.\n", MIN_STUDENTS);
            }

            printf("Goodbye!\n");
            return;   /* leave SDB_APP, program ends */
        }

        SDB_action(choice);
    }
}

void SDB_action(uint8 choice)
{
    switch (choice)
    {
        case 1:
        {
            SDB_AddEntry();
            break;
        }
        case 2:
        {
            printf("Used size: %u out of %u\n", SDB_GetUsedSize(), MAX_STUDENTS);
            break;
        }
        case 3:
        {
            uint32 id;
            printf("Enter ID to read: ");
            scanf("%u", &id);
            if (SDB_ReadEntry(id) == false)
                printf("Not found.\n");
            break;
        }
        case 4:
        {
            uint32 list[MAX_STUDENTS];
            uint8 count;
            uint8 i;
            SDB_GetList(&count, list);
            printf("There are %u students:\n", count);
            for (i = 0; i < count; i++)
                printf("- ID %u\n", list[i]);
            break;
        }
        case 5:
        {
            uint32 id;
            printf("Enter ID to check: ");
            scanf("%u", &id);
            if (SDB_IsIdExist(id) == true)
                printf("Yes, it exists.\n");
            else
                printf("No, it does not exist.\n");
            break;
        }
        case 6:
        {
            uint32 id;
            printf("Enter ID to delete: ");
            scanf("%u", &id);
            SDB_DeletEntry(id);
            break;
        }
        case 7:
        {
            if (SDB_IsFull() == true)
                printf("Yes, database is full.\n");
            else
                printf("No, there is still space.\n");
            break;
        }
        default:
        {
            printf("Invalid choice, try again.\n");
            break;
        }
    }
}

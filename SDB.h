/* SDB.h
   This file only DECLARES things. It says "these functions exist
   and this is what a student looks like" — the real code for each
   function is written in SDB.c */

#ifndef SDB_H
#define SDB_H

#include "STD.h"

#define MAX_STUDENTS 10   /* database can never hold more than this */
#define MIN_STUDENTS 3    /* database should hold at least this many */

/* PREPROCESSOR CHECK (compile-time, not runtime):
   If someone edits MIN_STUDENTS/MAX_STUDENTS above into nonsense
   (e.g. MIN bigger than MAX), the project will refuse to compile
   at all, with this exact error message. This can't check what the
   USER types while running — only what values are hard-coded here. */
#if MIN_STUDENTS >= MAX_STUDENTS
#error "MIN_STUDENTS must be smaller than MAX_STUDENTS"
#endif

/* One student's data */
typedef struct SimpleDb
{
    uint32 Student_ID;
    uint32 Student_year;
    uint32 Course1_ID;
    uint32 Course1_grade;
    uint32 Course2_ID;
    uint32 Course2_grade;
    uint32 Course3_ID;
    uint32 Course3_grade;
} student;

bool  SDB_IsFull();
uint8 SDB_GetUsedSize();
bool  SDB_AddEntry();
void  SDB_DeletEntry(uint32 id);
bool  SDB_ReadEntry(uint32 id);
void  SDB_GetList(uint8 *count, uint32 *list);
bool  SDB_IsIdExist(uint32 id);

/* These two belong to SDBAPP.c, but it is mentioned that ALL function
   declarations to live in this one header file. */
void  SDB_APP();
void  SDB_action(uint8 choice);

#endif

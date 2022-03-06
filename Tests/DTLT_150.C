/* dtlt_150.c

   Test of routines for a basic calendar printing application.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

char first_char (int day);
char second_char (int day);
void print_ptab (char ptab [6] [7] [2]);
void load_ptab (int mtab [6] [7], char ptab [6] [7] [2]);
void load_mtab (int year, int month, int mtab [6] [7]);
void print_calendar (int year, int month);

void main (void)
{
   char digit1, digit2;
   int i;
   
   printf ("Test of basic calendar printing application.\n\n");
   printf ("1. Test of routines to print digits.\n");
   printf ("         First   Second\n");
   printf ("Number   Digit   Digit\n");
   printf ("------   -----   ------\n\n");
   
   for (i = -2; i < 102; i++)
       {
       digit1 = first_char (i);
       digit2 = second_char (i);
       printf ("%6d     %c       %c\n", i, digit1, digit2);
       }

   printf ("\n2. Test printing calendar form - Gregorian, 28-day.\n\n");
   print_calendar (1953, MONTH_FEBRUARY); /* Month type 1, year type 5 */
   print_calendar (1982, MONTH_FEBRUARY); /* Month type 2, year type 6 */
   print_calendar (1955, MONTH_FEBRUARY); /* Month type 3, year type 7 */
   print_calendar (1961, MONTH_FEBRUARY); /* Month type 4, year type 1 */
   print_calendar (1979, MONTH_FEBRUARY); /* Month type 5, year type 2 */
   print_calendar (2002, MONTH_FEBRUARY); /* Month type 6, year type 3 */
   print_calendar (1969, MONTH_FEBRUARY); /* Month type 7, year type 4 */
   
   printf ("\n3. Test printing calendar form - Gregorian, 29-day.\n\n");
   print_calendar (1948, MONTH_FEBRUARY); /* Month type 1, year type 12 */
   print_calendar (1932, MONTH_FEBRUARY); /* Month type 2, year type 13 */
   print_calendar (1944, MONTH_FEBRUARY); /* Month type 3, year type 14 */
   print_calendar (1956, MONTH_FEBRUARY); /* Month type 4, year type  8 */
   print_calendar (1940, MONTH_FEBRUARY); /* Month type 5, year type  9 */
   print_calendar (2008, MONTH_FEBRUARY); /* Month type 6, year type 10 */
   print_calendar (1936, MONTH_FEBRUARY); /* Month type 7, year type 11 */
   
   printf ("\n4. Test printing calendar form - Gregorian, 30-day.\n\n");
   print_calendar (1981, MONTH_NOVEMBER);  /* Month type 1, year type  5 */
   print_calendar (1992, MONTH_JUNE    );  /* Month type 2, year type 11 */
   print_calendar (1960, MONTH_NOVEMBER);  /* Month type 3, year type 13 */
   print_calendar (1955, MONTH_JUNE    );  /* Month type 4, year type  7 */
   print_calendar (1982, MONTH_APRIL   );  /* Month type 5, year type  6 */
   print_calendar (1961, MONTH_SEPTEMBER); /* Month type 6, year type  1 */
   print_calendar (1979, MONTH_SEPTEMBER); /* Month type 7, year type  2 */   
   
   printf ("\n5. Test printing calendar form - Gregorian, 31-day.\n\n");
   print_calendar (1978, MONTH_JANUARY ); /* Month type 1, year type  1 */
   print_calendar (1982, MONTH_MARCH   ); /* Month type 2, year type  6 */
   print_calendar (1990, MONTH_MAY     ); /* Month type 3, year type  2 */
   print_calendar (2015, MONTH_JULY    ); /* Month type 4, year type  5 */
   print_calendar (1996, MONTH_AUGUST  ); /* Month type 5, year type  9 */
   print_calendar (1976, MONTH_OCTOBER ); /* Month type 6, year type 12 */
   print_calendar (1984, MONTH_DECEMBER); /* Month type 7, year type  8 */

   printf ("\n6. Test printing calendar form - Julian, 21-day.\n\n");
   print_calendar (1582, MONTH_OCTOBER ); /* Month type 2, year type 2 */

   printf ("\n7. Test printing calendar form - Julian, 28-day.\n\n");
   print_calendar (1489, MONTH_FEBRUARY); /* Month type 1, year type 5 */
   print_calendar (1490, MONTH_FEBRUARY); /* Month type 2, year type 6 */
   print_calendar (1491, MONTH_FEBRUARY); /* Month type 3, year type 7 */
   print_calendar (1038, MONTH_FEBRUARY); /* Month type 4, year type 1 */
   print_calendar (1067, MONTH_FEBRUARY); /* Month type 5, year type 2 */
   print_calendar (1146, MONTH_FEBRUARY); /* Month type 6, year type 3 */
   print_calendar (1253, MONTH_FEBRUARY); /* Month type 7, year type 4 */
   
   printf ("\n8. Test printing calendar form - Julian, 29-day.\n\n");
   print_calendar ( 840, MONTH_FEBRUARY); /* Month type 1, year type 12 */
   print_calendar (1412, MONTH_FEBRUARY); /* Month type 2, year type 13 */
   print_calendar (1032, MONTH_FEBRUARY); /* Month type 3, year type 14 */
   print_calendar (1156, MONTH_FEBRUARY); /* Month type 4, year type  8 */
   print_calendar (1224, MONTH_FEBRUARY); /* Month type 5, year type  9 */
   print_calendar (1348, MONTH_FEBRUARY); /* Month type 6, year type 10 */
   print_calendar (1332, MONTH_FEBRUARY); /* Month type 7, year type 11 */
   
   printf ("\n9. Test printing calendar form - Julian, 30-day.\n\n");
   print_calendar (1459, MONTH_APRIL    ); /* Month type 1, year type  2 */
   print_calendar ( 968, MONTH_JUNE     ); /* Month type 2, year type 11 */
   print_calendar ( 735, MONTH_NOVEMBER ); /* Month type 3, year type  7 */
   print_calendar (  34, MONTH_SEPTEMBER); /* Month type 4, year type  6 */
   print_calendar ( 331, MONTH_APRIL    ); /* Month type 5, year type  6 */
   print_calendar (1016, MONTH_JUNE     ); /* Month type 6, year type  8 */
   print_calendar ( 480, MONTH_NOVEMBER ); /* Month type 7, year type 10 */   
   
   printf ("\n10. Test printing calendar form - Julian, 31-day.\n\n");
   print_calendar ( 754, MONTH_DECEMBER); /* Month type 1, year type  3 */
   print_calendar (1420, MONTH_JANUARY ); /* Month type 2, year type  9 */
   print_calendar (1016, MONTH_MAY     ); /* Month type 3, year type  8 */
   print_calendar ( 602, MONTH_AUGUST  ); /* Month type 4, year type  2 */
   print_calendar (1311, MONTH_JULY    ); /* Month type 5, year type  6 */
   print_calendar (1224, MONTH_MARCH   ); /* Month type 6, year type  9 */
   print_calendar ( 813, MONTH_OCTOBER ); /* Month type 7, year type  7 */

   printf ("\nEnd of tests of basic calendar printing application.\n");
}

/* Utility print routine to print a calendar for one month in one year. */

void print_calendar (int year, int month)
{
   char ptab [6] [7] [2];
   int mtab [6] [7];

   printf ("          %s %5d\n\n", month_name (month), year);
   load_mtab (year, month, mtab);
   load_ptab (mtab, ptab);
   print_ptab (ptab);
   printf ("\n");
   
   return;
}

/* 
   Utility routine returns the value of the ten's position of an integer
   in the range of 0 to 99 as a character. Out-of-range inputs return 'X'.
   Input of zero returns a blank.
*/

char first_char (int n)
{
   char tab [10] = {' ', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
   
   if ((n < 0) || (n > 99))
      return ('X');
   
   return (tab [n / 10]);
}

/* 
   Utility routine returns the value of the unit position of an integer
   in the range of 0 to 99 as a character. Out-of-range inputs return 'X'.
   Input of zero returns a blank.
*/  

char second_char (int n)
{
   char tab [10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
   
   if ((n < 0) || (n > 99))
      return ('X');

   if (n == 0)
      return (' ');
         
   return (tab [n % 10]);
}

/*
   Utility routine loads the 'mtab' array with the correct set of
   day numbers for a given year and month. For elements in the 6 x 7
   array which should print as blanks, zeroes are loaded.

   The primary task of this routine is correctly to select the kind of
   month desired, in terms of its length and beginning DOW, and load
   the 'mtab' array. Rather than calculate the beginning positions and
   distribution of days for each call, it is simpler and faster to
   pre-calculate this information and simply select the correct set.

   In the case of invalid month (not in the range 1 through 12) or
   a returned month type which is not in the range 1 through 7, this
   routine returns an 'mtab' of all zeroes.
   
   There are 29 distinct kinds of months which must be considered:
   
   1. Months of 28 days. February, in common years. There are 7 cases,
      one for each day of the week.
      
   2. Months of 29 days. February, in leap years. There are 7 cases, one
      for each day of the week.
      
   3. Months of 30 days. April, June, September and November. There are
      7 cases, one for each day of the week.
      
   4. Months of 31 days. January, March, May, July, August and December.
      There are 7 cases, one for each day of the week. In addition, October
      qualifies, except for the year 1582, which is a special case.
      
   5. Months of 21 days. The month of October 1582 is a special case,
      since it is the boundary between the Julian and Gregorian calendars.
      The month has only 21 days.   
*/

void load_mtab (int year, int month, int mtab [6] [7])
{
   int row, col, type;
   
/* (1) 21-day table, October 1582, special case */   
   
   int tab_21_1 [6] [7] = { { 0,  1,  2,  3,  4, 15, 16},
                            {17, 18, 19, 20, 21, 22, 23},
                            {24, 25, 26, 27, 28, 29, 30},
                            {31,  0,  0,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };
                            
/* (7) 28-day February tables, common years */
   
   int tab_28_1 [6] [7] = { { 1,  2,  3,  4,  5,  6,  7},
                            { 8,  9, 10, 11, 12, 13, 14},
                            {15, 16, 17, 18, 19, 20, 21},
                            {22, 23, 24, 25, 26, 27, 28},
                            { 0,  0,  0,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };
                            
   int tab_28_2 [6] [7] = { { 0,  1,  2,  3,  4,  5,  6},
                            { 7,  8,  9, 10, 11, 12, 13},
                            {14, 15, 16, 17, 18, 19, 20},
                            {21, 22, 23, 24, 25, 26, 27},
                            {28,  0,  0,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_28_3 [6] [7] = { { 0,  0,  1,  2,  3,  4,  5},
                            { 6,  7,  8,  9, 10, 11, 12},
                            {13, 14, 15, 16, 17, 18, 19},
                            {20, 21, 22, 23, 24, 25, 26},
                            {27, 28,  0,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_28_4 [6] [7] = { { 0,  0,  0,  1,  2,  3,  4},
                            { 5,  6,  7,  8,  9, 10, 11},
                            {12, 13, 14, 15, 16, 17, 18},
                            {19, 20, 21, 22, 23, 24, 25},
                            {26, 27, 28,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_28_5 [6] [7] = { { 0,  0,  0,  0,  1,  2,  3},
                            { 4,  5,  6,  7,  8,  9, 10},
                            {11, 12, 13, 14, 15, 16, 17},
                            {18, 19, 20, 21, 22, 23, 24},
                            {25, 26, 27, 28,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };
                            
   int tab_28_6 [6] [7] = { { 0,  0,  0,  0,  0,  1,  2},
                            { 3,  4,  5,  6,  7,  8,  9},
                            {10, 11, 12, 13, 14, 15, 16},
                            {17, 18, 19, 20, 21, 22, 23},
                            {24, 25, 26, 27, 28,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_28_7 [6] [7] = { { 0,  0,  0,  0,  0,  0,  1},
                            { 2,  3,  4,  5,  6,  7,  8},
                            { 9, 10, 11, 12, 13, 14, 15},
                            {16, 17, 18, 19, 20, 21, 22},
                            {23, 24, 25, 26, 27, 28,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

/* (7) 29-day February tables, leap years */

   int tab_29_1 [6] [7] = { { 1,  2,  3,  4,  5,  6,  7},
                            { 8,  9, 10, 11, 12, 13, 14},
                            {15, 16, 17, 18, 19, 20, 21},
                            {22, 23, 24, 25, 26, 27, 28},
                            {29,  0,  0,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };
                            
   int tab_29_2 [6] [7] = { { 0,  1,  2,  3,  4,  5,  6},
                            { 7,  8,  9, 10, 11, 12, 13},
                            {14, 15, 16, 17, 18, 19, 20},
                            {21, 22, 23, 24, 25, 26, 27},
                            {28, 29,  0,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_29_3 [6] [7] = { { 0,  0,  1,  2,  3,  4,  5},
                            { 6,  7,  8,  9, 10, 11, 12},
                            {13, 14, 15, 16, 17, 18, 19},
                            {20, 21, 22, 23, 24, 25, 26},
                            {27, 28, 29,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_29_4 [6] [7] = { { 0,  0,  0,  1,  2,  3,  4},
                            { 5,  6,  7,  8,  9, 10, 11},
                            {12, 13, 14, 15, 16, 17, 18},
                            {19, 20, 21, 22, 23, 24, 25},
                            {26, 27, 28, 29,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_29_5 [6] [7] = { { 0,  0,  0,  0,  1,  2,  3},
                            { 4,  5,  6,  7,  8,  9, 10},
                            {11, 12, 13, 14, 15, 16, 17},
                            {18, 19, 20, 21, 22, 23, 24},
                            {25, 26, 27, 28, 29,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };
                            
   int tab_29_6 [6] [7] = { { 0,  0,  0,  0,  0,  1,  2},
                            { 3,  4,  5,  6,  7,  8,  9},
                            {10, 11, 12, 13, 14, 15, 16},
                            {17, 18, 19, 20, 21, 22, 23},
                            {24, 25, 26, 27, 28, 29,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_29_7 [6] [7] = { { 0,  0,  0,  0,  0,  0,  1},
                            { 2,  3,  4,  5,  6,  7,  8},
                            { 9, 10, 11, 12, 13, 14, 15},
                            {16, 17, 18, 19, 20, 21, 22},
                            {23, 24, 25, 26, 27, 28, 29},
                            { 0,  0,  0,  0,  0,  0,  0} };

/* (7) 30-day tables, April, June, September, November */

   int tab_30_1 [6] [7] = { { 1,  2,  3,  4,  5,  6,  7},
                            { 8,  9, 10, 11, 12, 13, 14},
                            {15, 16, 17, 18, 19, 20, 21},
                            {22, 23, 24, 25, 26, 27, 28},
                            {29, 30,  0,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };
                            
   int tab_30_2 [6] [7] = { { 0,  1,  2,  3,  4,  5,  6},
                            { 7,  8,  9, 10, 11, 12, 13},
                            {14, 15, 16, 17, 18, 19, 20},
                            {21, 22, 23, 24, 25, 26, 27},
                            {28, 29, 30,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_30_3 [6] [7] = { { 0,  0,  1,  2,  3,  4,  5},
                            { 6,  7,  8,  9, 10, 11, 12},
                            {13, 14, 15, 16, 17, 18, 19},
                            {20, 21, 22, 23, 24, 25, 26},
                            {27, 28, 29, 30,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_30_4 [6] [7] = { { 0,  0,  0,  1,  2,  3,  4},
                            { 5,  6,  7,  8,  9, 10, 11},
                            {12, 13, 14, 15, 16, 17, 18},
                            {19, 20, 21, 22, 23, 24, 25},
                            {26, 27, 28, 29, 30,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_30_5 [6] [7] = { { 0,  0,  0,  0,  1,  2,  3},
                            { 4,  5,  6,  7,  8,  9, 10},
                            {11, 12, 13, 14, 15, 16, 17},
                            {18, 19, 20, 21, 22, 23, 24},
                            {25, 26, 27, 28, 29, 30,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };
                            
   int tab_30_6 [6] [7] = { { 0,  0,  0,  0,  0,  1,  2},
                            { 3,  4,  5,  6,  7,  8,  9},
                            {10, 11, 12, 13, 14, 15, 16},
                            {17, 18, 19, 20, 21, 22, 23},
                            {24, 25, 26, 27, 28, 29, 30},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_30_7 [6] [7] = { { 0,  0,  0,  0,  0,  0,  1},
                            { 2,  3,  4,  5,  6,  7,  8},
                            { 9, 10, 11, 12, 13, 14, 15},
                            {16, 17, 18, 19, 20, 21, 22},
                            {23, 24, 25, 26, 27, 28, 29},
                            {30,  0,  0,  0,  0,  0,  0} };

/* 
   (7) 31-day tables, January, March, May, July, August, December 
   and October for all years except 1582.
*/

   int tab_31_1 [6] [7] = { { 1,  2,  3,  4,  5,  6,  7},
                            { 8,  9, 10, 11, 12, 13, 14},
                            {15, 16, 17, 18, 19, 20, 21},
                            {22, 23, 24, 25, 26, 27, 28},
                            {29, 30, 31,  0,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };
                            
   int tab_31_2 [6] [7] = { { 0,  1,  2,  3,  4,  5,  6},
                            { 7,  8,  9, 10, 11, 12, 13},
                            {14, 15, 16, 17, 18, 19, 20},
                            {21, 22, 23, 24, 25, 26, 27},
                            {28, 29, 30, 31,  0,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_31_3 [6] [7] = { { 0,  0,  1,  2,  3,  4,  5},
                            { 6,  7,  8,  9, 10, 11, 12},
                            {13, 14, 15, 16, 17, 18, 19},
                            {20, 21, 22, 23, 24, 25, 26},
                            {27, 28, 29, 30, 31,  0,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_31_4 [6] [7] = { { 0,  0,  0,  1,  2,  3,  4},
                            { 5,  6,  7,  8,  9, 10, 11},
                            {12, 13, 14, 15, 16, 17, 18},
                            {19, 20, 21, 22, 23, 24, 25},
                            {26, 27, 28, 29, 30, 31,  0},
                            { 0,  0,  0,  0,  0,  0,  0} };

   int tab_31_5 [6] [7] = { { 0,  0,  0,  0,  1,  2,  3},
                            { 4,  5,  6,  7,  8,  9, 10},
                            {11, 12, 13, 14, 15, 16, 17},
                            {18, 19, 20, 21, 22, 23, 24},
                            {25, 26, 27, 28, 29, 30, 31},
                            { 0,  0,  0,  0,  0,  0,  0} };
                            
   int tab_31_6 [6] [7] = { { 0,  0,  0,  0,  0,  1,  2},
                            { 3,  4,  5,  6,  7,  8,  9},
                            {10, 11, 12, 13, 14, 15, 16},
                            {17, 18, 19, 20, 21, 22, 23},
                            {24, 25, 26, 27, 28, 29, 30},
                            {31,  0,  0,  0,  0,  0,  0} };

   int tab_31_7 [6] [7] = { { 0,  0,  0,  0,  0,  0,  1},
                            { 2,  3,  4,  5,  6,  7,  8},
                            { 9, 10, 11, 12, 13, 14, 15},
                            {16, 17, 18, 19, 20, 21, 22},
                            {23, 24, 25, 26, 27, 28, 29},
                            {30, 31,  0,  0,  0,  0,  0} };
   
   int leap_year (int year);
   
   type = month_type (year, month);

   if ((month < 1) || (month > 12))
      {
      for (row = 0; row < 6; row++)
          {
          for (col = 0; col < 7; col++)
              mtab [row] [col] = 0;
          }
          
      return;    
      }

   if (month == 2)
      {
      if (!leap_year (year))
         {
         switch (type)
                {
                case 1:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_28_1 [row] [col];
                         }
                         
                     break;
                     
                case 2:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_28_2 [row] [col];
                         }
                         
                     break;
                     
                case 3:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_28_3 [row] [col];
                         }
                         
                     break;     
                     
                case 4:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_28_4 [row] [col];
                         }
                         
                     break;     
                     
                case 5:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_28_5 [row] [col];
                         }
                         
                     break;     
                     
                case 6:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_28_6 [row] [col];
                         }
                         
                     break;     
                 
                case 7:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_28_7 [row] [col];
                         }
                         
                     break; 
                     
                default:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = 0;
                         }
                         
                     break;
                }
         }
      else
         {
         switch (type)
                {
                case 1:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_29_1 [row] [col];
                         }
                         
                     break;
                     
                case 2:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_29_2 [row] [col];
                         }
                         
                     break;
                     
                case 3:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_29_3 [row] [col];
                         }
                         
                     break;     
                     
                case 4:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_29_4 [row] [col];
                         }
                         
                     break;     
                     
                case 5:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_29_5 [row] [col];
                         }
                         
                     break;     
                     
                case 6:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_29_6 [row] [col];
                         }
                         
                     break;     
                 
                case 7:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_29_7 [row] [col];
                         }
                         
                     break; 
                     
                default:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = 0;
                         }
                         
                     break;
                }
         }   
      }
   else
      {
      if ((month == 4) || (month == 6) || (month == 9) || (month == 11))
         {
         switch (type)
                {
                case 1:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_30_1 [row] [col];
                         }
                         
                     break;
                     
                case 2:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_30_2 [row] [col];
                         }
                         
                     break;
                     
                case 3:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_30_3 [row] [col];
                         }
                         
                     break;     
                     
                case 4:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_30_4 [row] [col];
                         }
                         
                     break;     
                     
                case 5:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_30_5 [row] [col];
                         }
                         
                     break;     
                     
                case 6:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_30_6 [row] [col];
                         }
                         
                     break;     
                 
                case 7:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = tab_30_7 [row] [col];
                         }
                         
                     break; 
                     
                default:
                     for (row = 0; row < 6; row++)
                         {
                         for (col = 0; col < 7; col++)
                             mtab [row] [col] = 0;
                         }
                         
                     break;
                }
         }
      else
         {
         if (month == 10)
            {
            if (year == 1582)
               {
               for (row = 0; row < 6; row++)
                   {
                   for (col = 0; col < 7; col++)
                        mtab [row] [col] = tab_21_1 [row] [col];
                   }
               }
            else
               {
               switch (type)
                      {
                      case 1:
                           for (row = 0; row < 6; row++)
                               {
                               for (col = 0; col < 7; col++)
                                   mtab [row] [col] = tab_31_1 [row] [col];
                               }
                         
                           break;
                     
                      case 2:
                           for (row = 0; row < 6; row++)
                               {
                               for (col = 0; col < 7; col++)
                                   mtab [row] [col] = tab_31_2 [row] [col];
                               }
                         
                           break;
                     
                      case 3:
                           for (row = 0; row < 6; row++)
                               {
                               for (col = 0; col < 7; col++)
                                   mtab [row] [col] = tab_31_3 [row] [col];
                               }
                         
                           break;     
                     
                      case 4:
                           for (row = 0; row < 6; row++)
                               {
                               for (col = 0; col < 7; col++)
                                   mtab [row] [col] = tab_31_4 [row] [col];
                               }
                         
                           break;     
                     
                      case 5:
                           for (row = 0; row < 6; row++)
                               {
                               for (col = 0; col < 7; col++)
                                   mtab [row] [col] = tab_31_5 [row] [col];
                               }
                         
                           break;     
                     
                      case 6:
                           for (row = 0; row < 6; row++)
                               {
                               for (col = 0; col < 7; col++)
                                   mtab [row] [col] = tab_31_6 [row] [col];
                               }
                         
                           break;     
                 
                      case 7:
                           for (row = 0; row < 6; row++)
                               {
                               for (col = 0; col < 7; col++)
                                   mtab [row] [col] = tab_31_7 [row] [col];
                               }
                         
                           break; 
                     
                      default:
                           for (row = 0; row < 6; row++)
                               {
                               for (col = 0; col < 7; col++)
                                   mtab [row] [col] = 0;
                               }
                         
                           break;
                      }     
               }   
            }
         else
            {
            switch (type)
                   {
                   case 1:
                        for (row = 0; row < 6; row++)
                            {
                            for (col = 0; col < 7; col++)
                                mtab [row] [col] = tab_31_1 [row] [col];
                            }
                         
                        break;
                     
                   case 2:
                        for (row = 0; row < 6; row++)
                            {
                            for (col = 0; col < 7; col++)
                                mtab [row] [col] = tab_31_2 [row] [col];
                            }
                         
                        break;
                     
                   case 3:
                        for (row = 0; row < 6; row++)
                            {
                            for (col = 0; col < 7; col++)
                                mtab [row] [col] = tab_31_3 [row] [col];
                            }
                         
                        break;     
                     
                   case 4:
                        for (row = 0; row < 6; row++)
                            {
                            for (col = 0; col < 7; col++)
                                mtab [row] [col] = tab_31_4 [row] [col];
                            }
                         
                        break;     
                     
                   case 5:
                        for (row = 0; row < 6; row++)
                            {
                            for (col = 0; col < 7; col++)
                                mtab [row] [col] = tab_31_5 [row] [col];
                            }
                         
                        break;     
                     
                   case 6:
                        for (row = 0; row < 6; row++)
                            {
                            for (col = 0; col < 7; col++)
                                mtab [row] [col] = tab_31_6 [row] [col];
                            }
                         
                        break;     
                 
                   case 7:
                        for (row = 0; row < 6; row++)
                            {
                            for (col = 0; col < 7; col++)
                                mtab [row] [col] = tab_31_7 [row] [col];
                            }
                         
                        break; 
                     
                   default:
                        for (row = 0; row < 6; row++)
                            {
                            for (col = 0; col < 7; col++)
                                mtab [row] [col] = 0;
                            }
                         
                        break;
                   }
            }   
         }   
      }   

   return;
}

/* 
   Auxilary routine for 'load_mtab ()', to return Gregorian or Julian 
   leap year. 
*/

int leap_year (int year)
{
   if (year > 1582)
      return (gregorian_leap_year (year));
   else
      return (julian_leap_year (year));   
}

/* 
   Utility routine loads the print table array, 'ptab', from a prepared
   month table array, 'mtab'. The array 'mtab' is a 6 x 7 integer array,
   pre-loaded with the proper positioning of day numbers in the 6 x 7
   matrix used for printing a month. In this array, elements which should
   print as blanks are loaded with zeroes. The array 'ptab' is a 6 x 7 x 2
   character array, corresponding in rows and columns to the 'mtab' array.
   The third index of each element holds the first and second digits of 
   the corresponding 'mtab' element as characters, for the purposes of
   printing and separate manipulation.
*/
   
void load_ptab (int mtab [6] [7], char ptab [6] [7] [2])
{
   int row, col;
 
    for (row = 0; row < 6; row++)
        {
        for (col = 0; col < 7; col++)
            {
            ptab [row] [col] [0] = first_char (mtab [row] [col]);
            ptab [row] [col] [1] = second_char (mtab [row] [col]);
            }
        }
 
    return;         
}
   
void print_ptab (char ptab [6] [7] [2])
{
   char *msg1 = "  Sun   Mon   Tue   Wed   Thu   Fri   Sat  "; 
   char *msg2 = "+-----+-----+-----+-----+-----+-----+-----+";
   int row;
   
   printf ("%s\n", msg1);
 
   for (row = 0; row < 6; row++)
       {
       printf ("%s\n", msg2);
       printf ("| %c%c  | %c%c  | %c%c  | %c%c  | %c%c  | %c%c  | %c%c  |\n",
               ptab [row] [0] [0], ptab [row] [0] [1], 
               ptab [row] [1] [0], ptab [row] [1] [1],  
               ptab [row] [2] [0], ptab [row] [2] [1],
               ptab [row] [3] [0], ptab [row] [3] [1],
               ptab [row] [4] [0], ptab [row] [4] [1],
               ptab [row] [5] [0], ptab [row] [5] [1],
               ptab [row] [6] [0], ptab [row] [6] [1]);
      }
      
   printf ("%s\n", msg2);
   
   return;        
}

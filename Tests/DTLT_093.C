/* dtlt_093.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Cross checks the 'iso_week_number' and 'year_type ()' functions.
   For 400 years, from A.D. 1601 to A.D. 2000, the program calculates
   the week number for 01 January of the year. If the week number is
   53, the program prints the year and year type. There are 71 such
   years, and they should all have year type 6, 7 or 13.

   That is, any such year falls into one of two classes:
   
   1. Year starts on Saturday, and is a common year (type 7).
      These years must follow a type 12 year, which starts
      on a Thursday and is a leap year.
      
   2. Year starts on Friday (types 6 and 13). Type 13 years are
      leap years, and therefore must follow type 5 years, which
      start on a Thursday and are common years. Type 6 years are
      common years, and may follow either a type 5 year, or a type
      11 year, which starts on a Wednesday and is a leap year.
      
      Assistance in classifying year types and organizing the
      check logic was provided by Constance Veening.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "iso_2.h"

void main (void)
{
   int year, week, yt, year2, yt2;
   struct DATE_INFO date;

   printf ("Cross check of ISO week number and year type routines.\n");
   printf ("Year type for years for which 01 January falls in week 53\n");
   printf ("     for the dates A.D. 1601 to A.D. 2000.\n\n");
   printf ("              --Previous-\n");
   printf ("Year   Type   Year   Type\n");
   printf ("----   ----   ----   ----\n\n");

   for (year = 1601; year < 2001; year++)
       {
       date = make_date (year, 1, 1);
       week = iso_week_number (&date);
       
       if (week == 53)
          {
          yt = year_type (year);
          year2 = year - 1;
          yt2 = year_type (year2);
          printf ("%4d   %4d   %4d   %4d\n", year, yt, year2, yt2);
          }
       }
   
   printf ("\nEnd of ISO week number and year type cross-check.\n");
   
   return;
}

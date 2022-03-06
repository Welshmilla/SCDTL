/* dtlt_094.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'iso_first_day_of_week ()' function suggested by Constance 
   Veening.
   
   The 'iso_first_day_of_week ()' function returns the date which is the 
   first day of the given week number, in the given year. The ISO week 
   number, 1 to 53, is used for the week number. This day is always a 
   Monday.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "iso_2.h"

void main (void)
{
   double jd;
   int y, year, week, index;
   int year_array [14] = {1989, 1990, 1991, 1986, 1987, 1993, 1994,
                          1984, 1968, 1980, 1992, 1976, 1988, 1972};
   struct DATE_INFO date;

   printf ("Test of ISO first day of week routine - Gregorian dates.\n");
   printf ("Test of date for each week of selected years.\n");
   
   for (y = 0; y < 14; y++)
       {
       year = year_array [y];
       printf ("\nYear : %4d    Year type : %d\n\n", year, (y + 1));
       printf (" Week    First day of week\n");
       printf ("Number   Year   Month   Day   Day of week\n");
       printf ("------   ----   -----   ---   -----------\n\n");
   
       for (week = 0; week < 55; week++)
           {
           date = iso_first_day_of_week (year, week);
           jd = date_to_JD0 (&date);
           index = day_of_week_index_JD0 (jd);
           printf ("%6d   %4d   %5d   %3d   %11s\n", 
                   week, date.year, date.month, date.day,
                   day_of_week_name (index));
           }
           
       printf ("\n");    
       }

   printf ("\nEnd of ISO first day of week test - Gregorian dates.\n");
   
   return;
}

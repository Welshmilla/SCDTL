/* dtlt_088.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'iso_week_number' function suggested by letters from Constance
   Veening and Joao de Magalhaes. This test checks the year boundary
   dates for selected years, to make sure that the last dates in a year,
   and the first dates in the following year, are correctly identified 
   as belonging to week 1, 52 or 53.

   Tests example years for each of the fourteen types of year in the
   perpetual Gregorian calendar, and the preceding year. There are seven 
   basic types of year, depending upon which day of the week (DOW) 
   01 January falls. Each of these basic types is further divided into 
   two sub-types, depending upon whether the year is a common year or 
   a leap year.
   
   For each type, the test year chosen is the one closest to, and which
   pre-dates, 1995.
   
   Here, we use a standard classification system for these 14 types,
   which assigns a type number to a year, as follows:
   
   Year   Year starts  Year is a   Year   Year starts  Year is a 
   Type     on DOW     leap year   Type     on DOW     leap year 
   ----   -----------  ---------   ----   -----------  --------- 
                                                               
     1     Sunday       No           8     Sunday       Yes
     2     Monday       No           9     Monday       Yes
     3     Tuesday      No          10     Tuesday      Yes
     4     Wednesday    No          11     Wednesday    Yes
     5     Thursday     No          12     Thursday     Yes
     6     Friday       No          13     Friday       Yes
     7     Saturday     No          14     Saturday     Yes
     
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "iso_2.h"

void main (void)
{
   double j, jd;
   int y, year, week, index;
   int year_array [14] = {1989, 1990, 1991, 1986, 1987, 1993, 1994,
                          1984, 1968, 1980, 1992, 1976, 1988, 1972};
   struct DATE_INFO date;

   printf ("Test of ISO week number routine.\n");
   printf ("Test of days around year boundaries.\n\n");
   
   for (y = 0; y < 14; y++)
       {
       year = year_array [y];
       date = make_date (year, 1, 1);
       jd = date_to_JD0 (&date);
       
       printf ("Year Type : %2d\n", (y + 1));
       printf ("---- Date ----                  Week\n");
       printf ("Year Month Day   Day of Week   Number\n");
       printf ("---- ----- ---   -----------   ------\n\n");
   
       for (j = (jd - 10.0); j < (jd + 11.0); j++)
           {
           date = JD0_to_date (j);
           index = day_of_week_index (&date);
           week = iso_week_number (&date);
           printf ("%4d %5d %3d   %11s   %6d\n", 
                   date.year, date.month, date.day, 
                   day_of_week_name (index), week);
           }
           
       printf ("\n");    
       }
       
   printf ("\nEnd of ISO week number routine test.\n");
   
   return;
}

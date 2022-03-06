/* dtlt_070.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'iso_week_number' function suggested by letters from Constance
   Veening and Joao de Magalhaes. This test focuses on Gregorian dates
   only.

   Tests one example year for each of the fourteen types of year in the
   perpetual Gregorian calendar. There are seven basic types of year, 
   depending upon which day of the week (DOW) 01 January falls. Each
   of these basic types is further divided into two sub-types, depending 
   upon whether the year is a common year or a leap year.
   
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
     
   NOTE: The output of this program should be re-directed into a 
   disk file, since it produces about 5600 lines of output.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "iso_2.h"

void main (void)
{
   int y, day, month, year, week, index, max_day;
   int year_array [14] = {1989, 1990, 1991, 1986, 1987, 1993, 1994,
                          1984, 1968, 1980, 1992, 1976, 1988, 1972};
   struct DATE_INFO date;

   printf ("Test of ISO week number routine - Gregorian dates.\n");
   printf ("Test of week number for each day of selected years.\n\n");
   
   for (y = 0; y < 14; y++)
       {
       year = year_array [y];
       printf ("\nYear : %4d    Year type : %d\n\n", year, (y + 1));
   
       for (month = 1; month < 13; month++)
           {
           printf ("Month : %s\n\n", month_name (month));
           printf ("Day   Day of week   Week\n");
           printf ("---   -----------   ----\n");

           max_day = days_in_month (month);
   
           if (month == 2)
              {
              if (gregorian_leap_year (year))
                 max_day++;
              }
      
           for (day = 1; day <= max_day; day++)
               {
               date = make_date (year, month, day);
               index = day_of_week_index (&date);
               week = iso_week_number (&date);
           
               if (index == DOW_MONDAY)
                  printf ("\n");
              
               printf (" %2d   %11s    %2d\n", 
                       day, day_of_week_name (index), week);
               }
           
           printf ("\n");     
           }
       }

   printf ("\nEnd of ISO week number routine test - Gregorian dates.\n");
   
   return;
}

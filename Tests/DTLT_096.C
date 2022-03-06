/* dtlt_096.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'iso_ywd_to_date ()' and 'iso_date_to_ywd ()' functions.
   
   The ISO_YWD structure is an alternative method of recording dates,
   in which the year is the calendar year, the week is the ISO week 
   number, and the day is the day number in the week, from 1 to 7.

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
   disk file, since it produces several thousand lines of output.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "iso_2.h"

void main (void)
{
   double jd1, jd2, jd3, jd;
   int y, year;
   int year_array [14] = {1989, 1990, 1991, 1986, 1987, 1993, 1994,
                          1984, 1968, 1980, 1992, 1976, 1988, 1972};
   struct DATE_INFO date1, date2, date3, date4;
   struct ISO_YWD ywd;

   printf ("Test of ISO date/ywd conversions - Gregorian dates.\n");
   
   for (y = 0; y < 14; y++)
       {
       year = year_array [y];
       printf ("\nYear : %4d    Year type : %d\n\n", year, (y + 1));

       date1 = make_date (year, 1, 1);
       date2 = make_date (year + 1, 1, 1);
       jd1 = date_to_JD0 (&date1);
       jd2 = date_to_JD0 (&date2);
       printf ("             Input Date   -ISO YWD--   Output Date\n");
       printf ("Julian Day   Year Mo Da   Year Wk Da   Year Mo Day Diff\n");
       printf ("----------   ---- -- --   ---- -- --   ---- -- --- ----\n\n");
   
       for (jd = jd1; jd < jd2; jd++)
           {
           date3 = JD0_to_date (jd);
           ywd = iso_date_to_ywd (&date3);
           date4 = iso_ywd_to_date (&ywd);
           jd3 = date_to_JD0 (&date4);
           printf ("%10.1lf   %4d %2d %2d   %4d %2d %2d   %4d %2d %3d",
                   jd, date3.year, date3.month, date3.day, 
                   ywd.year, ywd.week, ywd.day, 
                   date4.year, date4.month, date4.day);
           
           if (jd3 != jd)
              printf (" * \n");
           else
              printf ("\n");           
           }
           
       printf ("\n");    
       }

   printf ("\nEnd of ISO date/YWD conversions test - Gregorian dates.\n");
   
   return;
}

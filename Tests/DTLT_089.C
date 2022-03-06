/* dtlt_089.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the 'iso_week_number' function suggested by letters from Constance
   Veening and Joao de Magalhaes. This test checks the function for
   operation with Julian calendar dates and the special case years of 
   A.D. 1582 and 1583.

   Tests one example year for each of the fourteen types of year in the
   perpetual Julian calendar. There are seven basic types of year, 
   depending upon which day of the week (DOW) 01 January falls. Each
   of these basic types is further divided into two sub-types, depending 
   upon whether the year is a common year or a leap year.
   
   For each type, the test year chosen is one in the range of years
   A.D. 1476 to 1496.
   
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
   disk file, since it produces about 6000 lines of output.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "iso_2.h"

void main (void)
{
   double jd;
   int y, day, month, year, week, index, max_day;
   int year_array [14] = {1486, 1487, 1493, 1494, 1489, 1490, 1491,
                          1492, 1476, 1488, 1472, 1484, 1496, 1480};
   struct DATE_INFO date;

   printf ("Test of ISO week number routine - Julian dates.\n");
   printf ("\n1. Test of week number for each day of selected years.\n\n");
   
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
              if (julian_leap_year (year))
                 max_day++;
              }
      
           for (day = 1; day <= max_day; day++)
               {
               date = make_date (year, month, day);
               jd = date_to_JD0 (&date);
               index = day_of_week_index_JD0 (jd);
               week = iso_week_number (&date);
           
               if (index == DOW_MONDAY)
                  printf ("\n");
              
               printf (" %2d   %11s    %2d\n", 
                       day, day_of_week_name (index), week);
               }
           
           printf ("\n");     
           }
       }

/* 
   The years A.D. 1582 and 1583 are a special case, since the boundary
   between the Julian and Gregorian calendars occurs in A.D. 1582. For 
   dates from 01 JAN 1582 to 04 OCT 1582, the week number is a normal
   sequential value. After 04 OCT 1582, the week number is altered by 
   the calendar change, as follows:
   
   Week number   Starts on date   Ends on date
   -----------   --------------   ------------

       40        01 OCT 1582      17 OCT 1582   <- a 17-day 'week'
       41        18 OCT 1582      24 OCT 1582
       42        25 OCT 1582      31 OCT 1582
       43        01 NOV 1582      07 NOV 1582
       44        08 NOV 1582      14 NOV 1582
       45        15 NOV 1582      21 NOV 1582
       46        22 NOV 1582      28 NOV 1582
       47        29 NOV 1582      05 DEC 1582
       48        06 DEC 1582      12 DEC 1582
       49        13 DEC 1582      19 DEC 1582
       50        20 DEC 1582      26 DEC 1582
       51        27 DEC 1582      02 JAN 1583  <- last week number
       
   Note that the first two days of A.D. 1583 are also affected by the
   calendar switch, since 01 JAN and 02 JAN of 1583 are the Saturday
   and Sunday, respectively, of week 51 of A.D. 1582. Dates following
   02 JAN 1583 again follow the usual pattern. 
   
   The year A.D. 1582 is a typical 'year type 2' year for 01 JAN 1582
   to 04 OCT 1582. For dates 15 OCT 1582 to 31 DEC 1582, the year is
   a typical 'year type 6' year, using the classification system values
   returned by the 'year_type ()' routine.
*/
       
   printf ("\n2. Test of special case - A.D. 1582 and 1583.\n\n");
   
   year = 1582;
   printf ("Year : %4d\n\n", year);
   
   for (month = 1; month < 13; month++)
       {
       printf ("Month : %s\n\n", month_name (month));
       printf ("Day   Day of week   Week\n");
       printf ("---   -----------   ----\n\n");

       max_day = days_in_month (month);
   
       for (day = 1; day <= max_day; day++)
           {
           date = make_date (year, month, day);
           jd = date_to_JD0 (&date);
           index = day_of_week_index_JD0 (jd);
           week = iso_week_number (&date);
       
           if (index == DOW_MONDAY)
              printf ("\n");
          
           printf (" %2d   %11s    %2d\n", 
                   day, day_of_week_name (index), week);
           }
           
       printf ("\n");    
       }

   year = 1583;
   month = 1;
   printf ("\nYear : %4d\n\n", year);
   printf ("Month : %s\n\n", month_name (month));
   printf ("Day   Day of week   Week\n");
   printf ("---   -----------   ----\n\n");

   for (day = 1; day < 18; day++)
       {
       date = make_date (year, month, day);
       jd = date_to_JD0 (&date);
       index = day_of_week_index_JD0 (jd);
       week = iso_week_number (&date);
       
       if (index == DOW_MONDAY)
          printf ("\n");
       
       printf (" %2d   %11s    %2d\n", 
               day, day_of_week_name (index), week);
       }

   printf ("\nEnd of ISO week number routine test - Julian dates.\n");
   
   return;
}

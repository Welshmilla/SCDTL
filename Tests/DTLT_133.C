/* dtlt_133.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of the Persian Solar calendar.

   The original code for the Persian Solar calendar was supplied by Mr.
   Hamed Eshraghian. It has been modified for consistency with the 
   general SCDTL system. 

   Structurally, the Persian Solar calendar contains twelve months. 
   The first six months contain 31 days each. Months 7 through 11
   contain 30 days each. The twelfth month contains 29 days in common
   years and 30 days in leap years, giving 365 days per common year
   and 366 days per leap year. 
   
   The leap year rule is relatively complex, and produces a leap year 
   approximately every four years. In effect, the rule causes leap year
   to be postponed by a year after every 6 to 8 occurrences, so that
   leap years occur regularly every 4 years for about 30 years. At that
   time, the leap year is postponed to the fifth year. Then another regular 
   four-year cycle resumes. 
   
   The intended purpose of this rule is to produce a better short-term 
   match between actual year length and the calendar. Where the Gregorian 
   calendar waits 100 years to correct an entire day, the Persian Solar 
   calendar gradually corrects the length over the entire period, so that 
   the cumulative error is smaller, on average, than it is for the Gregorian 
   calendar. The downside of this improvement in accuracy is a rule which 
   greatly complicates the calculation of a linear day count, such as the 
   Julian Day number.

   Information from Mr. Hamed Eshraghian:
        
   1. The calendar was formally adopted in Iran on 31 March 1925 A.D. 
      (11 Farvardin 1304 A.H.S.). 
   
   2. The epoch of the calendar is 19 March 622 A.D. (1 Farvardin 1 A.H.S.), 
      or 119 days before the Migration of the Prophet Muhammad from Mecca to 
      Medina.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "persis_2.h" 

void print_util_1 (int year, int month, int day);
void print_util_2 (int year, int n);

void main (void)
{
   int year, month, day;
      
   printf ("Tests of Persian Solar calendar.\n");
   printf ("1. Test of conversion to and from JD# for selected dates.\n");
   printf ("    Input                           Output    \n");
   printf (" Persian Solar                  Persian Solar \n");
   printf ("Year  Month Day   Julian Day   Year  Month Day\n");
   printf ("----- ----- ---   ----------   ----- ----- ---\n\n");

   print_util_1 (   1,  1,  1);
   print_util_1 (   1, 12, 29);
   print_util_1 (   4,  1,  1);
   print_util_1 (   4, 12, 30);
   print_util_1 (   5,  1,  1);
   print_util_1 (1303, 12, 29);
   print_util_1 (1304,  1,  1);
   print_util_1 (1304, 12, 30);
   print_util_1 (1305,  1,  1);
   print_util_1 (1315,  5, 10);
   print_util_1 (1365, 12, 29);
   print_util_1 (1366,  1,  1);
   print_util_1 (1366,  1,  2);
   print_util_1 (1373,  4, 27);
   print_util_1 (1374,  8, 11);
   print_util_1 (1375,  6,  7);
   print_util_1 (3378, 12, 29);
   print_util_1 (3379,  1,  1);

   printf ("\n");
   
   for (year = 1000; year < 31001; year += 1000)
       print_util_1 (year, 1, 1);
   
   print_util_1 (32000,  1,  1);    
   print_util_1 (32767, 12, 29);    

   printf ("\n");
   
   for (year = 500; year < 31501; year += 1000)
       print_util_1 (year, ((year % 12) + 1), ((year % 29) + 1));
       
   printf ("\n2. Test of Persian Solar leap years, from 1 to 100.\n");
   printf ("Leap Year\n");
   printf ("---------\n\n");
     
   for (year = 1; year < 101; year++)
       {
       if (persis_leap_year (year))
          printf ("  %5d\n", year);
       }

   printf ("\n3. Test of Persian Solar month names.\n");
   printf ("Month   Month Name\n");
   printf ("-----   ---------------\n\n");
   
   for (month = -1; month < 14; month++)
       printf ("%5d   %15s\n", month, persis_month_name (month));
       
   printf ("\n4. Test of Persian Solar day names.\n");
   printf ("Day Index    Day Name\n");
   printf ("---------   -----------\n\n");
   
   for (day = -1; day < 8; day++)
       printf ("%9d   %11s\n", day, persis_day_name (day));    

   printf ("\n5. Test of days in month routine.\n");
   printf ("Year   Month   Days\n");
   printf ("----   -----   ----\n\n");
   
   year = 1;   /* common year */
   
   for (month = 1; month < 13; month++)
       printf ("%4d   %5d   %4d\n", year, month, 
               persis_days_in_month (year, month));

   printf ("\n");
   
   year = 4;   /* leap year */
   
   for (month = 1; month < 13; month++)
       printf ("%4d   %5d   %4d\n", year, month, 
               persis_days_in_month (year, month));

   printf ("\n6. Test of day number / date routines.\n");
   printf ("-- Input ---   -Persian Solar-   -- Output --\n");
   printf ("Year    Day#   Year  Month Day   Year    Day#\n");
   printf ("-----   ----   ----- ----- ---   -----   ----\n\n");

   print_util_2 (0,   0);
   print_util_2 (0, 365);
   print_util_2 (1,  -1);
   print_util_2 (1,   0);
   print_util_2 (1,   1);
   print_util_2 (1,   2);
   print_util_2 (1, 365);
   
   printf ("\n");
   
   print_util_2 (1,   1);
   print_util_2 (1,  32);
   print_util_2 (1,  63);
   print_util_2 (1,  94);
   print_util_2 (1, 125);
   print_util_2 (1, 156);
   print_util_2 (1, 187);
   print_util_2 (1, 217);
   print_util_2 (1, 247);
   print_util_2 (1, 277);
   print_util_2 (1, 307);
   print_util_2 (1, 337);
   
   printf ("\n");
   
   print_util_2 (3, 365);
   print_util_2 (4,  -1);
   print_util_2 (4,   0);
   print_util_2 (4,   1);
   print_util_2 (4,   2);
   print_util_2 (4, 365);
   print_util_2 (4, 366);
   print_util_2 (4, 367);
   
   printf ("\n");
   
   print_util_2 (32767, 365);      
   print_util_2 (32767, 366);

   printf ("\nEnd of Persian Solar calendar tests.\n");
          
   return;
}

void print_util_1 (int year, int month, int day)
{
   double jd;
   struct DATE_INFO date1, date2;
   
   date1 = make_date (year, month, day);
   jd = persis_date_to_JD0 (&date1);
   date2 = JD0_to_persis_date (jd);
   
   printf ("%5d %5d %3d   %10.1lf   %5d %5d %3d\n", 
           date1.year, date1.month, date1.day, jd,
           date2.year, date2.month, date2.day);
           
   return;        
}

void print_util_2 (int year, int n)
{
   int n1;
   struct DATE_INFO date;
   
   date = day_number_to_persis_date (year, n);
   n1 = persis_day_number (&date);
   printf ("%5d   %4d   %5d %5d %3d   %5d   %4d\n", 
           year, n, date.year, date.month, date.day, year, n1);
   
   return;
}

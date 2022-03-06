/* dtlt_083.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Macedonian calendar.

   Frank Parise describes a 'Syro-Macedonian (Greek)' calendar, with the
   epoch of 01 SEP -311. Hatcher describes a 'Macedonian' calendar, with
   the same epoch. 
   
   The Parise calendar consists of 365 days, with an extra day every 4 
   years. There are 12 months of 30 days, and an epagomenal period of 5 
   days at the end of the year (6 days in leap years). Parise describes
   this calendar as one established by Seleucus Necator, a general under 
   Alexander the Great, based on an earlier one, used in Syria for several 
   centuries prior to his conquest. The Greeks accepted this calendar, 
   according to Parise, but changed the date of the new year to 1 September,
   in the Julian dating.
   
   Thus, the Parise calendar consists of 12 months of 30 days, and an
   epagomenal period of 5 or 6 days at the end of the year.
   
   Hatcher, however, describes the 'Macedonian' calendar as being a type
   of 'Julian' calendar, with the Julian pattern of months. The new year
   starts on 1 September, and the intercalated day falls at the end of the
   sixth month.
   
   The Hatcher calendar consists of 12 months in the Julian pattern, of
   5 months of {31, 30, 31, 30, 31} days, with no epagomenal period. The 
   months have the following lengths:
   
   Month   Days in month
   -----   -------------
   7           31 <-+
   8           30   |
   9           31   |
   10          30   |
   11          31 <-+
   12          31 <-+
   1           30   |
   2           31   |
   3           30   |
   4           31 <-+
   5           31
   6           28 (29 in leap years)
   
   The two systems, therefore, disagree on the details of the month 
   structure, but agree on epoch and number of days per year. Here, we
   elect to use the Hatcher system.
   
   Historical information is from "The Book of Calendars", Frank Parise, 
   Calendar structure information is based on the generalized equations
   in D.A. Hatcher, Quarterly Journal of the Royal Astronomical Society, 
   volume 26, number 2, 1985, pages 151-155. The equations themselves are
   not used, as they produce erroneous results for this calendar.
   
   Dates are in the Era of Alexander.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "macedo_2.h"

void print_util_1 (int y, int m, int d);
void print_util_2 (struct DATE_INFO *date);

void main (void)
{
   int month, days, year;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of Macedonian calendar functions.\n");
   printf ("\n1. Test of JD / Macedonian date conversion.\n");
   printf ("- Input --   -Macedonian  Date -   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");

   for (jdl = 1607707L;jdl < 1609172L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_macedonian_date (jd);
       jd2 = macedonian_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of days in Macedonian month.\n");
   printf ("Year   Month   Days in month\n");
   printf ("----   -----   -------------\n\n");
     
   year = 1;  
     
   for (month = -2; month < 15; month++)
       {
       days = macedonian_days_in_month (year, month);
       printf ("%4d   %5d   %2d\n", year, month, days);
       }

   printf ("\n");
   
   year = 4;  
     
   for (month = -2; month < 15; month++)
       {
       days = macedonian_days_in_month (year, month);
       printf ("%4d   %5d   %2d\n", year, month, days);
       }    
       
   printf ("\n3. Test of Macedonian date validation function.\n");
   printf ("------ Date -------\n");
   printf ("Year    Month   Day   Valid\n");
   printf ("-----   -----   ---   -----\n\n");

   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);

   for (year = 1; year < 5; year += 3)
       {   
       for (month = 1; month < 13; month++)
           {
           print_util_1 (year, month, 1);
           days = macedonian_days_in_month (year, month);
           print_util_1 (year, month, days);
           print_util_1 (year, month, (days + 1));
           }
       }
   
   printf ("\n4. Test of New Year date correspondence, Parise.\n");
   printf ("Macedonian Date            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
 
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1; date.year < 37; date.year++)
       {
       jd = macedonian_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day);
       }

/* 
   Parise gives no month names for this calendar, which was used over
   a wide area. Presumably, local names were employed.
   
   For the purpose of testing, we use the month names from the calendar
   called the 'Macedonian' by Parise, the epoch of which is 04 OCT -525,
   and is designated as the 'Western Macedonian' in Parise's date table.
   This calendar is similar to the Babylonian calendar, being luni-solar
   with 354 days, and a periodic intercalated month. The months consist
   alternately of 29 or 30 days. 
   
   These month names MAY have been used for the later Macedonian calendar.
*/   

   printf ("\n5. Test of month names.\n");
   printf ("Month    Month Name \n");
   printf ("-----   ------------\n\n");
   
   for (month = 0; month < 15; month++)
       printf ("%5d   %12s\n", month, macedonian_month_name (month));

   printf ("\n6. Test of leap years.\n");
   printf ("Year   Leap Year\n");
   printf ("----   ---------\n\n");
   
   for (year = 1; year < 37; year++)
       {
       if (macedonian_leap_year (year))
          printf ("%4d   Yes\n", year);
       else
          printf ("%4d   No\n", year);
       }

   printf ("\n7. Test of equivalent dates for leap year.\n");
   printf ("Macedonian Date            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
     
   for (date.year = 1; date.year < 9; date.year++)
       {
       date.month = 6;
       
       date.day = 27;
       print_util_2 (&date);
       
       date.day = 28;
       print_util_2 (&date);

       if (macedonian_leap_year (date.year))
          {
          date.day = 29;
          print_util_2 (&date);
          }
               
       date.month = 7;
       
       date.day = 1;
       print_util_2 (&date);
               
       date.day = 2;
       print_util_2 (&date);
               
       printf ("\n");
       }
       
   printf ("\n8. Test of year end transitions.\n");
   printf ("Macedonian Date            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
     
   for (date.year = 1; date.year < 17; date.year++)
       {
       date.month = 12;
       
       date.day = 30;
       print_util_2 (&date);
       
       date.day = 31;
       print_util_2 (&date);

       date2.year = date.year + 1;        
       date2.month = 1;
       
       date2.day = 1;
       print_util_2 (&date2);
               
       date2.day = 2;
       print_util_2 (&date2);
               
       printf ("\n");
       }    
       
   printf ("\nEnd of Macedonian calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_macedonian (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}

void print_util_2 (struct DATE_INFO *date)
{
   double jd;
   struct DATE_INFO date2;
   
   jd = macedonian_date_to_JD0 (date);
   date2 = JD0_to_date (jd);
   printf ("%5d %5d %3d %10.1lf %5d %5d %3d\n", 
           date->year, date->month, date->day, jd, 
           date2.year, date2.month, date2.day);
           
   return;        
}

/* dtlt_087.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Ethiopian calendar.

   Two groups of people resisted the general sweep of Islam in the
   seventh and eighth centuries A.D. through northern Africa. One of 
   these groups was the Copts, the other was the Ethiopians. Both 
   retained the Alexandrian Era calendar from the first centuries A.D.,
   and as a probable consequence of being geographically isolated from 
   the rest of Christendom, did not adopt the 'Western' calendar, either.

   The calendar is a type of Alexandrian calendar, consisting of 12
   uniform months of 30 days, and an epagomenal period of 5 days (6 days
   in leap years) added at the end of the year. Leap years occur every
   4 years. Parise states that leap years occur every four years after
   the start of epoch (years 4, 8, 12, ...), while Hatcher states that
   leap years occur every four years, beginning with the third year
   (years 3, 7, 11, ...).

   Historical information is from "The Book of Calendars", Frank Parise, 
   and Julian Day number conversions are based on the values in D.A. Hatcher, 
   Quarterly Journal of the Royal Astronomical Society, volume 26, number 2, 
   1985, pages 151-155.
   
   Parise gives the Era of Alexander as 5502 B.C. (-5501), while Hatcher 
   gives the epoch as JD# -284654, or -5492 AUG 29, a difference of 9 years.
   Parise gives the epoch of the Ethiopian calendar as 7 AUG 29 (YMD),
   while Hatcher and other authorities give it as 8 AUG 29 (YMD), a 
   difference of one year.
   
   Ethiopian dates are given in the 'Era of Incarnation', according to
   Hatcher.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "ethiop_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int year, month, days;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of Ethiopian calendar functions.\n");
   printf ("\n1. Test of JD / Ethiopian date conversion.\n");
   printf ("- Input --   -- Ethiopian Date -   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (jdl = 1724219L; jdl < 1725686L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_ethiopian_date (jd);
       jd2 = ethiopian_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of days in Ethiopian month.\n");
   printf ("Year   Month   Days in month\n");
   printf ("----   -----   -------------\n\n");
     
   for (year = 1; year < 6; year++)
       {
       for (month = -2; month < 15; month++)
           {
           days = ethiopian_days_in_month (year, month);
           printf ("%4d   %5d   %2d\n", year, month, days);
           }
           
       printf ("\n");    
       }
       
   printf ("\n3. Test of Ethiopian date validation function.\n");
   printf ("------ Date -------\n");
   printf ("Year    Month   Day   Valid\n");
   printf ("-----   -----   ---   -----\n\n");

   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);
   
   for (year = 1; year < 6; year++)
       {
       for (month = 1; month < 14; month++)
           {
           print_util_1 (year, month, 1);
           days = ethiopian_days_in_month (year, month);
           print_util_1 (year, month, days);
           print_util_1 (year, month, (days + 1));
           }
       }

/* 
   Parise gives the equivalent Julian dates for the beginning of
   the year in the Ethiopian calendar. The first such equivalence is:
   
   Year 1 Month 1 Day 1 Ethiopian = 7 AUG 29 (YMD).
   
   This value differs from that given by Hatcher, who uses the epoch of 
   JD# 1724221, or 8 AUG 29, one year later. We use the Hatcher date.
*/
   
   printf ("\n4. Test of epoch date correspondence, Parise.\n");
   printf ("- Julian Date -            Ethiopian Date-\n");
   printf ("Year  Month Day Julian Day Year  Month Day Julian Day\n");
   printf ("----- ----- --- ---------- ----- ----- --- ----------\n\n");
     
   date.year = 8;
   date.month = 8;
     
   for (date.day = 25; date.day < 32; date.day++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_ethiopian_date (jd);
       jd2 = ethiopian_date_to_JD0 (&date2);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d %10.1lf\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day, jd2);
       }

/* 
   We use Hatcher's epoch of 8 AUG 29, not Parise's epoch of 7 AUG 29.
   Therefore, all dates are displaced by one year, relative to the
   table published in Parise.
*/
   
   printf ("\n5. Test of New Year date correspondence, Parise.\n");
   printf ("Ethiopian Date-            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
 
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1; date.year < 129; date.year++)
       {
       jd = ethiopian_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day);
       }

   printf ("\n6. Test of Ethiopian month names.\n");
   printf ("Index   Month Name\n");
   printf ("-----   ----------\n\n");
     
   for (month = -2; month < 15; month++)
       printf ("%5d   %10s\n", month, ethiopian_month_name (month));
   
   printf ("\nEnd of Ethiopian calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_ethiopian (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}

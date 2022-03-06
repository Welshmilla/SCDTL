/* dtlt_080.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Nabonassar era (Egyptian Mobile) calendar.

   Nabonassar was a king of Chaldea (747 to 734 B.C.). During his
   reign, advisers developed a calendar to correct the Babylonian
   luni-solar calendar. The calendar consists of a vague year of
   365 days, with no intercalation. There are 12 months of 30 days,
   and an epagomenal period of 5 days at the end. A week of 7 days
   was used. The day began at noon. 
   
   The close association with the Babylonian calendar makes the use of 
   its month names likely. Local month names may have been employed, as 
   well, since the calendar was used over a large geographical area for
   a large period of time.

   Historical information is from "The Book of Calendars", Frank Parise, 
   and Julian Day number conversions are based on the values in D.A. 
   Hatcher, Quarterly Journal of the Royal Astronomical Society, 
   volume 26, number 2, 1985, pages 151-155.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "nabona_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int month, days;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of Nabonassar Era calendar functions.\n");
   printf ("\n1. Test of JD / Nabonassar date conversion.\n");
   printf ("- Input --   - Nabonassar Date -   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (jdl = 1448636L; jdl < 1449005L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_nabonassar_date (jd);
       jd2 = nabonassar_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of days in Nabonassar month.\n");
   printf ("Index   Days in month\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 15; month++)
       {
       days = nabonassar_days_in_month (month);
       printf ("%5d         %2d\n", month, days);
       }
       
   printf ("\n3. Test of Nabonassar month names - Babylonian.\n");
   printf ("Index   Month name\n");
   printf ("-----   ----------\n\n");
     
   for (month = -2; month < 15; month++)
       printf ("%5d   %10s\n", month, nabonassar_month_name (month));
       
   printf ("\n4. Test of Nabonassar date validation function.\n");
   printf ("------ Date -------\n");
   printf ("Year    Month   Day   Valid\n");
   printf ("-----   -----   ---   -----\n\n");

   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);
   print_util_1 (1, 1, 1);
   print_util_1 (1, 12, 30);
   print_util_1 (1, 13, 5);
   print_util_1 (1, 13, 6);

/* 
   Parise gives the equivalent Julian dates for the beginning of
   the year in the Nabonassar Era. The first such equivalence is:
   
   Year 1 Month 1 Day 1 Era of Nabonassar = 26 FEB -746 (747 B.C.).
   
   This is JD# 1448638.
*/
   
   printf ("\n5. Test of epoch date correspondence, Parise.\n");
   printf ("- Julian Date -            Nabonassar Date\n");
   printf ("Year  Month Day Julian Day Year  Month Day Julian Day\n");
   printf ("----- ----- --- ---------- ----- ----- --- ----------\n\n");
     
   date.year = -746;
   date.month = 2;
     
   for (date.day = 24; date.day < 29; date.day++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_nabonassar_date (jd);
       jd2 = nabonassar_date_to_JD0 (&date2);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d %10.1lf\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day, jd2);
       }

/* 
   Because there is no intercalary day, and a vague year of 365 days
   is used, the Nabonassar calendar advances one day every 4 years,
   with respect to the Julian calendar.
*/
      
   printf ("\n6. Test of New Year date correspondence, Parise.\n");
   printf ("Nabonassar Date            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
 
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1; date.year < 201; date.year++)
       {
       jd = nabonassar_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day);
       }
   
   printf ("\nEnd of Nabonassar Era calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_nabonassar (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}

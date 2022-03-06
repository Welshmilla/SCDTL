/* dtlt_081.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Armenian Era (Armenian Mobile) calendar.

   The Era of the Armenians was established in the mid-sixth century
   (A.D.). The calendar is based on a vague solar year of 365 days,
   with no intercalary days. A week of 7 days was used. Month names
   were local, reflecting Armenian dialects, Greek or Arabic. With
   the establishment of Christianity in the 13th century, the Julian
   calendar supplanted the Armenian.

   The C. Edward Sachau translation of al-Biruni's 'Vestiges of the Past',
   London, 1879, does not supply any mention of month names for the
   Armenian calendar.

   Historical information is from "The Book of Calendars", Frank Parise, 
   and Julian Day number conversions are based on the values in D.A. Hatcher, 
   Quarterly Journal of the Royal Astronomical Society, volume 26, number 2, 
   1985, pages 151-155.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "armeni_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int month, days;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of Armenian Era calendar functions.\n");
   printf ("\n1. Test of JD / Armenian date conversion.\n");
   printf ("- Input --   -- Armenian Date --   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (jdl = 1922866L; jdl < 1923236L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_armenian_date (jd);
       jd2 = armenian_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of days in Armenian month.\n");
   printf ("Index   Days in month\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 15; month++)
       {
       days = armenian_days_in_month (month);
       printf ("%5d         %2d\n", month, days);
       }
       
   printf ("\n3. Test of Armenian date validation function.\n");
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
   the year in the Armenian Era. The first such equivalence is:
   
   Year 1 Month 1 Day 1 Era of the Armenians = 09 JUL 552.
   
   This is JD# 1922866.
   
   This value differs from that given by Hatcher, who uses the
   epoch of JD# 1922868, or 11 JUL 552, two days later. Changing the
   value of 'j' in Hatcher's equations from 317 to 319 alters the epoch
   accordingly to match Parise's dates.
   
*/
   
   printf ("\n4. Test of epoch date correspondence, Parise.\n");
   printf ("- Julian Date -            -Armenian Date-\n");
   printf ("Year  Month Day Julian Day Year  Month Day Julian Day\n");
   printf ("----- ----- --- ---------- ----- ----- --- ----------\n\n");
     
   date.year = 552;
   date.month = 7;
     
   for (date.day = 7; date.day < 15; date.day++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_armenian_date (jd);
       jd2 = armenian_date_to_JD0 (&date2);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d %10.1lf\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day, jd2);
       }

/* 
   Because there is no intercalary day, and a vague year of 365 days
   is used, the Armenian calendar advances one day every 4 years,
   with respect to the Julian calendar.
*/
      
   printf ("\n5. Test of New Year date correspondence, Parise.\n");
   printf ("-Armenian Date-            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
 
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1; date.year < 129; date.year++)
       {
       jd = armenian_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day);
       }
   
   printf ("\nEnd of Armenian Era calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_armenian (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}

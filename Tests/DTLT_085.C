/* dtlt_085.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Persian (Persian Mobile) calendar.

   The Era of Yazdejird (Yezdezred) was established when Yazdejird 
   mounted the throne of Persia on 16 JUN 632. He was the last
   hereditary king of Persia for many centuries.
   
   The calendar consists of a vague year of 365 days, consisting of
   12 uniform months of 30 days, and an epagomenal period of 5 days,
   which falls between the eighth and ninth months.
   
   At the time that the calendar was implemented, most Persians were 
   Zoroastrians, and used the Zoroastrian calendar, which was only in
   slight disagreement with the Yazdejird calendar at the time. The 
   fact that the two calendars were in near agreement promoted the
   acceptance of the Yazdejird calendar.

   The Parise text implies that the epagomenal days occurred at the 
   end of the year, while the Hatcher paper explicitly states that they
   were inserted between the eighth and ninth months. This statement
   is consistent with the facts about the 'Persian' calendar supplied
   by al-Biruni in his 'Vestiges of the Past', A.D. 1000.
   
   Historical information is from "The Book of Calendars", Frank Parise, 
   and Julian Day number conversions are based on the values in D.A. Hatcher, 
   Quarterly Journal of the Royal Astronomical Society, volume 26, number 2, 
   1985, pages 151-155.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "persim_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int month, days;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Tests of Persian mobile Yazdejird Era calendar functions.\n");
   printf ("\n1. Test of JD / Persian date conversion.\n");
   printf ("- Input --   --  Persian Date --   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (jdl = 1952061L; jdl < 1953527L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_persim_date (jd);
       jd2 = persim_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of days in Persian mobile month.\n");
   printf ("Index   Days in month\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 15; month++)
       {
       days = persim_days_in_month (month);
       printf ("%5d         %2d\n", month, days);
       }
       
   printf ("\n3. Test of Persian mobile date validation function.\n");
   printf ("------ Date -------\n");
   printf ("Year    Month   Day   Valid\n");
   printf ("-----   -----   ---   -----\n\n");

   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);
   
   for (month = 1; month < 9; month++)
       {
       print_util_1 (1, month, 30);
       print_util_1 (1, month, 31);
       }
       
   for (days = 1; days < 7; days++)
       print_util_1 (1, 9, days);

   for (month = 10; month < 14; month++)
       {
       print_util_1 (1, month, 30);
       print_util_1 (1, month, 31);
       }

/* 
   Parise gives the equivalent Julian dates for the beginning of
   the year in the Persian Era. The first such equivalence is:
   
   Year 1 Month 1 Day 1 Era of Yezdezred = 16 JUN 632.
   
   This is JD# 1952063.
   
   This value is same as that given by Hatcher. 
*/
   
   printf ("\n4. Test of epoch date correspondence, Parise.\n");
   printf ("- Julian Date -            -Persian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day Julian Day\n");
   printf ("----- ----- --- ---------- ----- ----- --- ----------\n\n");
     
   date.year = 632;
   date.month = 6;
     
   for (date.day = 13; date.day < 20; date.day++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_persim_date (jd);
       jd2 = persim_date_to_JD0 (&date2);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d %10.1lf\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day, jd2);
       }

/* 
   Because there is no intercalary day, and a vague year of 365 days
   is used, the Persian calendar advances one day every 4 years,
   with respect to the Julian calendar.
*/
      
   printf ("\n5. Test of New Year date correspondence, Parise.\n");
   printf ("-Persian Date -            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
 
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1; date.year < 85; date.year++)
       {
       jd = persim_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day);
       }

   printf ("\n6. Test of Persian month names.\n");
   printf ("Month   Month Name\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 15; month++)
       {
       days = persim_days_in_month (month);
       printf ("%5d   %13s\n", month, persim_month_name (month));
       }
   
   printf ("\nEnd of Persian mobile Yazdejird Era calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_persim (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}

/* dtlt_086.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Khwarizmian (Khwarizmian Mobile) Era of Yazdejird calendar.

   The Era of Yazdejird was established with the seating of Yazdejird
   (Yazdezred) on the throne of Persia, 16 JUN 632. The Khwarizmian,
   or Chorasmian, calendar is based upon this calendar, but has an
   epoch 5 days later, on 21 JUN 632.
   
   The calendar is based on a vague solar year of 365 days, consisting
   of 12 uniform months of 30 days and an epagomenal period of 5 days
   at the end of the year. There are no intercalary days. The C. Edward 
   Sachau translation of al-Biruni's 'Vestiges of the Past', London, 1879, 
   supplies month names for the Khwarizmian calendar, but only in the 
   Chorasmian script (page 57 and page 82). This calendar is most similar
   in structure to the Armenian.

   "The Book of Calendars", Frank Parise, gives no information regarding
   this calendar. Julian Day number conversions are based on the values 
   in D.A. Hatcher, Quarterly Journal of the Royal Astronomical Society, 
   volume 26, number 2, 1985, pages 151-155.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "khwari_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int month, days;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of Khwarizmian Era calendar functions.\n");
   printf ("\n1. Test of JD / Khwarizmian date conversion.\n");
   printf ("- Input --   - Khwarizmian Date-   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (jdl = 1952066L; jdl < 1953531L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_khwarizmian_date (jd);
       jd2 = khwarizmian_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of days in Khwarizmian month.\n");
   printf ("Index   Days in month\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 15; month++)
       {
       days = khwarizmian_days_in_month (month);
       printf ("%5d         %2d\n", month, days);
       }
       
   printf ("\n3. Test of Khwarizmian date validation function.\n");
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
   The equivalent Julian date for the beginning of the year in the 
   Khwarizmian Era of Yazdejird is:
   
   Year 1 Month 1 Day 1 Era of Yazdejird = 21 JUN 632.
   
   This is JD# 1952068.
*/
   
   printf ("\n4. Test of epoch date correspondence.\n");
   printf ("- Julian Date -            Khwarizmn. Date\n");
   printf ("Year  Month Day Julian Day Year  Month Day Julian Day\n");
   printf ("----- ----- --- ---------- ----- ----- --- ----------\n\n");
     
   date.year = 632;
   date.month = 6;
     
   for (date.day = 18; date.day < 25; date.day++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_khwarizmian_date (jd);
       jd2 = khwarizmian_date_to_JD0 (&date2);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d %10.1lf\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day, jd2);
       }

/* 
   Because there is no intercalary day, and a vague year of 365 days
   is used, the Khwarizmian calendar advances one day every 4 years,
   with respect to the Julian calendar.
*/
      
   printf ("\n5. Test of New Year date correspondence.\n");
   printf ("Khwarizmn. Date            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
 
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1; date.year < 129; date.year++)
       {
       jd = khwarizmian_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day);
       }
   
   printf ("\nEnd of Khwarizmian Era of Yazdejird calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_khwarizmian (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}

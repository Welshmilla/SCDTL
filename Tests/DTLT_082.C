/* dtlt_082.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Zoroastrian calendar.

   The Era of Zoroaster begins with the birth of the founder of
   the religion, Zoroaster. Parise gives this date as -388 MAR 03
   (March 3, 389 B.C.) in his text, but begins his table with
   -387 MAR 03 (3 March 388 B.C.). The table indicates years B.C.,
   and not astronomical years, so the discrepancy is unexplained.
   
   The calendar is based on a vague solar year of 365 days, with no 
   intercalary days. 

   Historical information is from "The Book of Calendars", Frank Parise, 
   and Julian Day number conversions are based on the generalized equations
   in D.A. Hatcher, Quarterly Journal of the Royal Astronomical Society, 
   volume 26, number 2, 1985, pages 151-155. Hatcher gives no values for 
   this calendar, but its similarity to the Armenian calendar allows these
   values to be established.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "zoroas_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int month, days;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of Zoroastrian Era calendar functions.\n");
   printf ("\n1. Test of JD / Zoroastrian date conversion.\n");
   printf ("- Input --   -Zoroastrian Date -   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (jdl = 1579766L; jdl < 1580136L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_zoroaster_date (jd);
       jd2 = zoroaster_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of days in Zoroastrian month.\n");
   printf ("Index   Days in month\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 15; month++)
       {
       days = zoroaster_days_in_month (month);
       printf ("%5d         %2d\n", month, days);
       }
       
   printf ("\n3. Test of Zoroastrian date validation function.\n");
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
   print_util_1 (1, 12, 31);
   print_util_1 (1, 13, 5);
   print_util_1 (1, 13, 6);

/* 
   Parise gives the equivalent Julian dates for the beginning of
   the year in the Zoroastrian Era. The first such equivalence is:
   
   Year 1 Month 1 Day 1 Era of the Zoroastrians = 03 MAR -387.
   
   This is JD# 1579768.
   
   This date differs from that given in the preceding text, which is
   March 3, 389 B.C., or JD# 1579403 (03 MAR -388). Here, the table
   epoch is used, since the table contains more date equivalents for
   testing than the single text date.
   
*/
   
   printf ("\n4. Test of epoch date correspondence, Parise.\n");
   printf ("- Julian Date -            Zoroastan. Date\n");
   printf ("Year  Month Day Julian Day Year  Month Day Julian Day\n");
   printf ("----- ----- --- ---------- ----- ----- --- ----------\n\n");
     
   date.year = -387;
   date.month = 3;
     
   for (date.day = 1; date.day < 7; date.day++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_zoroaster_date (jd);
       jd2 = zoroaster_date_to_JD0 (&date2);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d %10.1lf\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day, jd2);
       }

/* 
   Because there is no intercalary day, and a vague year of 365 days
   is used, the Zoroastrian calendar advances one day every 4 years,
   with respect to the Julian calendar.
*/
      
   printf ("\n5. Test of New Year date correspondence, Parise.\n");
   printf ("Zoroastan. Date            - Julian Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day\n");
   printf ("----- ----- --- ---------- ----- ----- ---\n\n");
 
   date.month = 1;
   date.day = 1;
   
   for (date.year = 1; date.year < 81; date.year++)
       {
       jd = zoroaster_date_to_JD0 (&date);
       date2 = JD0_to_date (jd);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day);
       }

   printf ("\n6. Test of month names.\n");
   printf ("Month    Month Name \n");
   printf ("-----   ------------\n\n");
   
   for (month = -1; month < 15; month++)
       printf ("%5d   %12s\n", month, zoroaster_month_name (month));
       
   printf ("\n7. Test of day names.\n");
   printf ("Month   Day       Day Name   \n");
   printf ("-----   ---   ---------------\n\n");
   
   month = 12;
   
   for (days = -1; days < 32; days++)
       {
       printf ("%5d   %3d   %12s\n", month, days, 
               zoroaster_day_name (month, days));
       }        
       
   month = 13;
       
   for (days = -1; days < 7; days++)
       {
       printf ("%5d   %3d   %12s\n", month, days, 
               zoroaster_day_name (month, days));
       }
       
   printf ("\nEnd of Zoroastrian Era calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_zoroaster (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}

/* dtlt_066.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of ancient Egyptian calendar functions.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "egypt_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int month, days;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of ancient Egyptian calendar functions.\n");
   printf ("\n1. Test of JD / Egyptian date conversion.\n");
   printf ("- Input --   -- Egyptian Date --   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (jdl = 705131L; jdl < 705501L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_egyptian_date (jd);
       jd2 = egyptian_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of days in ancient Egyptian month.\n");
   printf ("Index   Days in month\n");
   printf ("-----   -------------\n\n");
     
   for (month = -2; month < 20; month++)
       {
       days = egyptian_days_in_month (month);
       printf ("%5d         %2d\n", month, days);
       }
       
   printf ("\n3. Test of ancient Egyptian month names - early period.\n");
   printf ("Index   Month name\n");
   printf ("-----   ----------\n\n");
     
   for (month = -2; month < 20; month++)
       printf ("%5d   %10s\n", month, egyptian_month_name_early (month));
       
   printf ("\n4. Test of Egyptian month names - late period, Coptic.\n");
   printf ("Index   Month name\n");
   printf ("-----   ----------\n\n");
     
   for (month = -2; month < 20; month++)
       printf ("%5d   %10s\n", month, egyptian_month_name_late (month));
       
   printf ("\n5. Test of Egyptian month names - late period, Greek.\n");
   printf ("Index   Month name\n");
   printf ("-----   ----------\n\n");
     
   for (month = -2; month < 20; month++)
       printf ("%5d   %10s\n", month, egyptian_month_name_greek (month));    

   printf ("\n6. Test of date validation function.\n");
   printf ("------ Date -------\n");
   printf ("Year    Month   Day   Valid\n");
   printf ("-----   -----   ---   -----\n\n");

   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);
   print_util_1 (0, 1, 1);
   print_util_1 (1, 1, 1);
   print_util_1 (0, 13, 5);
   print_util_1 (0, 13, 6);

/* 
   Neugebauer, "A History of Ancient Mathematical Astronomy", Part 3,
   Springer-Verlag, New York, 1975, page 1064, says that -21 AUG 29 
   is the first deviation of the 'alexandrian year' introduced by Augustus
   from the traditional Egyptian year (no intercalary days). The 
   correspondence given is:
   
   -21 AUG 29 (Julian) = Thoth 1 (Egyptian) = Epagomena 6 (Alexandrian)
   
   and hence,
   
   -21 AUG 30 (Julian) = Thoth 2 (Egyptian) = Thoth 1     (Alexandrian).
*/
   
   printf ("\n7. Test of date correspondence, Neugebauer.\n");
   printf ("- Julian Date -            -Egyptian Date-\n");
   printf ("Year  Month Day Julian Day Year  Month Day Julian Day\n");
   printf ("----- ----- --- ---------- ----- ----- --- ----------\n\n");
     
   date.year = -21;
   date.month = 8;
     
   for (date.day = 20; date.day < 32; date.day++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_egyptian_date (jd);
       jd2 = egyptian_date_to_JD0 (&date2);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d %10.1lf\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day, jd2);
       }
   
   printf ("\nEnd of ancient Egyptian calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
 
   status = valid_date_egyptian (&date);
   
   if (status)
      printf ("%5d   %5d   %3d     Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d     No\n", y, m, d);   
   
   return;
}

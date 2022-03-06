/* dtlt_067.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of basic Egyptian Coptic calendar functions.

   References are to O. L. Harvey, "Calendar Conversions By Way of the
   Julian Day Number", American Philosophical Society, Philadelphia, 1983.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "coptic_2.h"

void print_util_1 (int y, int m, int d);

void main (void)
{
   int year, month, day;
   double jd, jd2;
   long jdl;
   struct DATE_INFO date, date2;

   printf ("Test of Egyptian Coptic calendar functions.\n");
   printf ("\n1. Test of JD / Coptic date conversion.\n");
   printf ("- Input --   --- Coptic Date ---   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   for (jdl = 1824663L; jdl < 1825031L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_coptic_date (jd);
       jd2 = coptic_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n2. Test of days at end of years.\n");
   printf ("- Input --   --- Coptic Date ---   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
        
   for (jdl = 1825025L; jdl < 1825035L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_coptic_date (jd);
       jd2 = coptic_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }

   printf ("\n");
   
   for (jdl = 1825390L; jdl < 1825400L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_coptic_date (jd);
       jd2 = coptic_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
   
   printf ("\n");
   
   for (jdl = 1825755L; jdl < 1825765L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_coptic_date (jd);
       jd2 = coptic_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }

   printf ("\n");
   
   for (jdl = 1826120L; jdl < 1826130L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_coptic_date (jd);
       jd2 = coptic_date_to_JD0 (&date);
       printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
               jd, date.year, date.month, date.day, jd2, (jd - jd2));
       }
       
   printf ("\n3. Test of Egyptian Coptic leap year.\n");
   printf ("Year    Leap Year\n");
   printf ("-----   ---------\n\n");
     
   for (year = 0; year < 13; year++)
       printf ("%5d   %5d\n", year, coptic_leap_year (year) );

/* Harvey, page 27, example gives year 1698, month 6, day 16. */

   printf ("\n4. Test of O.L. Harvey example conversion.\n");
   printf ("- Input --   --- Coptic Date ---   - Output -\n");
   printf ("Julian Day   Year    Month   Day   Julian Day   Difference\n");
   printf ("----------   -----   -----   ---   ----------   ----------\n\n");
     
   jd = 2445024.0;
   date = JD0_to_coptic_date (jd);
   jd2 = coptic_date_to_JD0 (&date);
   printf ("%10.1lf   %5d   %5d   %3d   %10.1lf   %10.1lf\n", 
           jd, date.year, date.month, date.day, jd2, (jd - jd2));

   printf ("\n5. Test of days in Coptic month.\n");
   printf ("Year    Month   Days\n");
   printf ("-----   -----   ----\n\n");
   
   year = 1694; /* common year */
   
   for (month = -2; month < 21; month++)
       {
       day = coptic_days_in_month (month, year);
       printf ("%5d   %5d   %4d\n", year, month, day);
       }
   
   printf ("\n");
       
   year = 1695; /* leap year */
   
   for (month = -2; month < 21; month++)
       {
       day = coptic_days_in_month (month, year);
       printf ("%5d   %5d   %4d\n", year, month, day);
       }    
       
   printf ("\n6. Test of Coptic month name.\n");
   printf ("Month      Name\n");
   printf ("-----   ----------\n\n");
   
   for (month = -2; month < 21; month++)
       printf ("%5d   %10s\n", month, coptic_month_name (month));


   printf ("\n7. Test of Coptic date validation.\n");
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
   print_util_1 (1, 13, 6);
   print_util_1 (2, 13, 6);
   print_util_1 (3, 13, 6);
   print_util_1 (4, 13, 6);       

/* 
   Neugebauer, "A History of Ancient Mathematical Astronomy", Part 3,
   Springer-Verlag, New York, 1975, page 1064, says that -21 AUG 29 
   is the first deviation of the 'alexandrian year' introduced by Augustus
   from the traditional Egyptian year (no intercalary days). The 
   correspondence given is:
   
   -21 AUG 29 (Julian) = Thoth 1 (Egyptian) = Epagomena 6 (Alexandrian)
   
   and hence,
   
   -21 AUG 30 (Julian) = Thoth 2 (Egyptian) = Thoth 1     (Alexandrian).
   
   The Coptic rule is the Alexandrian rule. 
   
   In addition, Neugebauer also gives the correspondence of:
   
   287 AUG 30 (Julian) = Diocletian 4 Thoth 1, and the Diocletian rule
   is also the Alexandrian and Coptic rule, for a second check.
*/
   
   printf ("\n8. Test of date correspondence, Neugebauer.\n");
   printf ("- Julian Date -            - Coptic Date -\n");
   printf ("Year  Month Day Julian Day Year  Month Day Julian Day\n");
   printf ("----- ----- --- ---------- ----- ----- --- ----------\n\n");
     
   date.year = -21;
   date.month = 8;
     
   for (date.day = 20; date.day < 32; date.day++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_coptic_date (jd);
       jd2 = coptic_date_to_JD0 (&date2);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d %10.1lf\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day, jd2);
       }
       
   printf ("\n");
        
   date.year = 287;
   date.month = 8;
     
   for (date.day = 20; date.day < 32; date.day++)
       {
       jd = date_to_JD0 (&date);
       date2 = JD0_to_coptic_date (jd);
       jd2 = coptic_date_to_JD0 (&date2);
       printf ("%5d %5d %3d %10.1lf %5d %5d %3d %10.1lf\n", 
               date.year, date.month, date.day, jd, 
               date2.year, date2.month, date2.day, jd2);
       }    
   
   printf ("\nEnd of Egyptian Coptic calendar tests.\n");
 
   return;        
}

void print_util_1 (int y, int m, int d)
{
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
   
   status = valid_date_coptic (&date);
   
   if (status)
      printf ("%5d   %5d   %3d   Yes\n", y, m, d);
   else
      printf ("%5d   %5d   %3d   No\n", y, m, d);
      
   return;   
}

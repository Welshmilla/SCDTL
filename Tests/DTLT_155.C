/* dtlt_155.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Nabonassar era (Egyptian Mobile) calendar. This test
   checks published date equivalents in Woolard, "The Era of
   Nabonassar", Sky and Telescope, volume 1, number 1, pages 9-10.

   Julian Day number conversions are based on the values in D.A. 
   Hatcher, Quarterly Journal of the Royal Astronomical Society, 
   volume 26, number 2, 1985, pages 151-155.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_6.h"
#include "nabona_2.h"

void print_util_1 (void);
void print_util_2  (int year);
void print_util_3 (void);
void print_util_4  (int year);

void main (void)
{
   int year;

   printf ("Test of Nabonassar Era calendar functions.\n");

/* 
   Parise gives the date equivalence of:
   
   Year 1 Month 1 Day 1 Era of Nabonassar = 26 FEB -746 (747 B.C.),
   which is JD# 1448638.
   
   Woolard gives the same date equivalence, but reckons the first day 
   as JD# 1448639, calling it the 'current' day, since days were 
   reckoned from noon of the meridian of Alexandria.
   
   Because there is no intercalary day, and a vague year of 365 days
   is used, the Nabonassar calendar advances one day every 4 years,
   with respect to the Julian calendar.
*/
      
   printf ("\n1. Test of New Year date correspondence, Woolard, Table 1.\n");
   print_util_1 ();
   
   for (year = 1; year < 9; year++)
       print_util_2 (year);

   printf ("\n");
          
   for (year = 227; year < 233; year++)
       print_util_2 (year);    
   
   printf ("\n");
       
   for (year = 747; year < 753; year++)
       print_util_2 (year);       
 
   printf ("\n");
 
   for (year = 1451; year < 1466; year++)
       print_util_2 (year);
 
   printf ("\n");
 
   for (year = 1688; year < 1690; year++)
       print_util_2 (year);
 
   printf ("\n");
 
   for (year = 2912; year < 2915; year++)
       print_util_2 (year);
 
   printf ("\n");
   
   for (year = 2921; year < 2923; year++)
       print_util_2 (year);

   printf ("\n2. Test of New Year date correspondence, Woolard, Table 2.\n");
   print_util_3 ();
   
   for (year = 2688; year < 2698; year++)
       print_util_4 (year);
   
   printf ("\nEnd of Nabonassar Era calendar tests.\n");
 
   return;        
}

void print_util_1 (void)
{
   printf ("Nabonassar Date                - Julian Date -\n");
   printf ("Year  Month Day   Julian Day   Year  Month Day\n");
   printf ("----- ----- ---   ----------   ----- ----- ---\n\n");
   
   return;
}

void print_util_2 (int year)
{
   double jd;
   struct DATE_INFO date, date2;
 
   date.year = year;  
   date.month = 1;
   date.day = 1;
   
   jd = nabonassar_date_to_JD0 (&date);
   date2 = JD0_to_julian_proleptic (jd);
   printf ("%5d %5d %3d   %10.1lf   %5d %5d %3d\n", 
            date.year, date.month, date.day, jd, 
            date2.year, date2.month, date2.day);
   
   return;
}

void print_util_3 (void)
{
   printf ("Nabonassar                - Julian -   Gregorian\n");
   printf ("Year Mo Da   Julian Day   Year Mo Da   Year Mo Da\n");
   printf ("---- -- --   ----------   ---- -- --   ---- -- --\n\n");
   
   return;
}

void print_util_4 (int year)
{
   double jd;
   struct DATE_INFO date, date_j, date_g;
 
   date.year = year;  
   date.month = 1;
   date.day = 1;
   
   jd = nabonassar_date_to_JD0 (&date);
   date_j = JD0_to_julian_proleptic (jd);
   date_g = JD0_to_date (jd);
   printf ("%4d %2d %2d   %10.1lf   %4d %2d %2d   %4d %2d %2d\n", 
            date.year, date.month, date.day, jd, 
            date_j.year, date_j.month, date_j.day,
            date_g.year, date_g.month, date_g.day);
   
   return;
}

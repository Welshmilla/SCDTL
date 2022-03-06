/* dtlt_180.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests basic functions in the 'Goddess Lunar Calendar', invented 
   by Peter Meyer.

*/

#include <stdio.h>
#include "dateinfo.h"
#include "glc_2.h"

void print_util_1 (int y, int m, int d);
void print_util_2 (int year);
void print_util_3 (int year, int month);
void print_util_4 (int month);
void print_util_5 (int month);
void print_util_6 (int month);
void print_util_7 (int y, int m, int d);
void print_util_8 (long jdl);

void main (void)
{
   int year, month;
   char *tab1 [2] = {"Common", " Leap "};
   
   printf ("Test of Goddess Lunar Calendar (GLC) basic functions.\n");
   printf ("\n1. Test of GLC date validation function.\n");
   printf ("-- GLC Date ---\n");
   printf ("Year  Month Day     Valid\n");
   printf ("----- ----- ---     -----\n\n");

   print_util_1 (0, 0, 0);
   print_util_1 (-1, 1, 1);
   print_util_1 (1, -1, 1);   
   print_util_1 (1, 1, -1);
   print_util_1 (1, 0, 1);
   print_util_1 (1, 1, 0);
   print_util_1 (1, 26, 1);
   print_util_1 (1, 1, 31);
   print_util_1 (1, 2, 30);
   print_util_1 (0, 24, 31);
   print_util_1 (0, 24, 30);
   print_util_1 (0, 24, 29);
   print_util_1 (1, 24, 31);
   print_util_1 (1, 24, 30);
   print_util_1 (1, 24, 29);
   print_util_1 (4, 24, 31);
   print_util_1 (4, 24, 30);
   print_util_1 (4, 24, 29);
   print_util_1 (51, 24, 31);
   print_util_1 (51, 24, 30);
   print_util_1 (51, 24, 29);
   print_util_1 (204, 24, 31);
   print_util_1 (204, 24, 30);
   print_util_1 (204, 24, 29);
   print_util_1 (2040, 24, 31);
   print_util_1 (2040, 24, 30);
   print_util_1 (2040, 24, 29);
   print_util_1 (32767, 24, 30);
   print_util_1 (32767, 24, 29);

   printf ("\n2a. Test of GLC leap year function.\n");
   printf ("GLC\n");
   printf ("Year Class    Year Class    Year Class    Year Class\n");
   printf ("---- ------   ---- ------   ---- ------   ---- ------\n\n");

   for (year = 0; year < 205; year += 4)
       {
       printf ("%4d %6s   %4d %6s   %4d %6s   %4d %6s\n",
               year, tab1 [glc_leap_year (year)],
               (year + 1), tab1 [glc_leap_year (year + 1)],
               (year + 2), tab1 [glc_leap_year (year + 2)],
               (year + 3), tab1 [glc_leap_year (year + 3)]);
       }

   printf ("\n2b. Test of GLC leap year function - leap years.\n");
   printf ("GLC\n");
   printf ("Year  Class\n");
   printf ("----- -----\n\n");
             
   print_util_2 (400);
   print_util_2 (4000);
   print_util_2 (510);
   print_util_2 (5100);
   print_util_2 (1020);
   print_util_2 (10200);
   print_util_2 (2040);
   print_util_2 (20400);
   print_util_2 (1530);
   print_util_2 (15300);
   print_util_2 (255);
   print_util_2 (2550);
   print_util_2 (25500);
   print_util_2 (306);
   print_util_2 (3060);
   print_util_2 (30600);
   print_util_2 (357);
   print_util_2 (3570);
   print_util_2 (408);
   print_util_2 (4080);
   print_util_2 (459);
   print_util_2 (4590);

   printf ("\n2c. Test of GLC leap year function - common years.\n");
   printf ("GLC\n");
   printf ("Year  Class\n");
   printf ("----- -----\n\n");
      
   print_util_2 (2039);
   print_util_2 (5099);
   print_util_2 (32767);

   printf ("\n3. Test of GLC days in month for year function.\n");
   printf (" GLC Date     Days in\n");
   printf ("Year  Month    Month\n");
   printf ("----- -----   -------\n\n");

   for (year = -1; year < 2; year++)
       {
       for (month = 0; month < 27; month++)
           print_util_3 (year, month);
           
       printf ("\n");    
       }

   printf ("\n4. Test of GLC days in month function.\n");
   printf (" GLC    Days in\n");
   printf ("Month    Month\n");
   printf ("-----   -------\n\n");

   for (month = -1; month < 27; month++)
       print_util_4 (month);
       
   printf ("\n5. Test of GLC month name function.\n");
   printf (" GLC\n");
   printf ("Month    Month Name\n");
   printf ("-----   ------------\n\n");

   for (month = -1; month < 27; month++)
       print_util_5 (month);
       
   printf ("\n6. Test of GLC month name abbreviation function.\n");
   printf (" GLC\n");
   printf ("Month   Abr\n");
   printf ("-----   ---\n\n");

   for (month = -1; month < 27; month++)
       print_util_6 (month);
       
   printf ("\n7. Test of GLC date to JD# conversion function.\n");
   printf ("-- GLC Date ---\n");
   printf ("Year  Month Day   Julian Day #\n");
   printf ("----- ----- ---   ------------\n\n");

   print_util_7 (0, 0, 0);            /*        0, error */
   print_util_7 (0, 1, 1);            /*   237819 */
   print_util_7 (2996, 24, 20);       /*  2450358 */
   print_util_7 (2996, 23, 13);       /*  2450321 */
   print_util_7 (2997,2, 22);         /*  2450450 */
   print_util_7 (3000, 1, 1);         /*  2452613 */
   print_util_7 (3064, 5, 21);        /*  2500000 */
   print_util_7 (32767, 25, 30);      /* 24429276 */
   print_util_7 (32767, 25, 31);      /*        0, error */
   
   printf ("\n8. Test of JD# to GLC date conversion function.\n");
   printf ("               -- GLC Date ---\n");
   printf ("Julian Day #   Year  Month Day\n");
   printf ("------------   ----- ----- ---\n\n");

   print_util_8 (0L);                  /*     0,  0,  0, error */
   print_util_8 (237819L);             /*     0,  1,  1 */
   print_util_8 (2450358L);            /*  2996, 24, 20 */
   print_util_8 (2450321L);            /*  2996, 23, 13 */
   print_util_8 (2450450L);            /*  2997,  2, 22 */
   print_util_8 (2452613L);            /*  3000,  1,  1 */ 
   print_util_8 (2500000L);            /*  3064,  5, 21 */ 
   print_util_8 (24429276L);           /* 32767, 12, 30 */
   print_util_8 (24429277L);           /*     0,  0,  0, error */
   
   printf ("\nEnd of GLC basic function tests.\n");
   
   return;   
}

void print_util_1 (int y, int m, int d)
{
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
   
   if (valid_date_glc (&date))
      printf ("%5d %5d %3d     Yes\n", y, m, d);
   else    
      printf ("%5d %5d %3d     No\n", y, m, d);
      
   return;
}

void print_util_2 (int year)
{
   if (glc_leap_year (year))
      printf ("%5d Leap\n", year);
   else    
      printf ("%5d Common\n", year);
      
   return;
}

void print_util_3 (int year, int month)
{
   int d;
   
   d = glc_days_in_month_for_year (year, month);
   printf ("%5d %5d   %7d\n", year, month, d);
      
   return;
}

void print_util_4 (int month)
{
   int d;
   
   d = glc_days_in_month (month);
   printf ("%5d   %7d\n", month, d);
      
   return;
}

void print_util_5 (int month)
{
   printf ("%5d   %12s\n", month, glc_month_name (month));
      
   return;
}

void print_util_6 (int month)
{
   printf ("%5d   %3s\n", month, glc_month_abbreviation (month));
      
   return;
}

void print_util_7 (int y, int m, int d)
{
   double jd;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
   
   jd = glc_date_to_JD0 (&date);
   printf ("%5d %5d %3d   %12.2lf\n", y, m, d, jd);
      
   return;
}

void print_util_8 (long jdl)
{
   double jd;
   struct DATE_INFO date;
   
   jd = (double) jdl;
   
   date = JD0_to_glc_date (jd);
   printf ("%12.2lf   %5d %5d %3d\n", jd, date.year, date.month, date.day);
      
   return;
}

/* dtlt_166.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the basic functions for the Jalali calendar, a solar calendar
   which was a 'reform' of the Persian Yezdegird calendar, prompted
   by Jalal-ad-Din Malik Shah (A.D. 1072-1092).
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "jalali_2.h"

void print_util_1 (int y, int m, int d);
void print_util_2 (int y, int m, int d);
void print_util_3 (long jdl);
void print_util_4 (int y, int m, int d);

void main (void)
{
   char *blank = " ";
   double jd;
   int y, m, d;
   long jdl;
   struct DATE_INFO jdate;
   
   printf ("\nJalali calendar basic function tests.\n");
   printf ("\nTest 1. Test leap year function.\n");
   printf ("Jal.   Leap\n");
   printf ("Year   Year\n");
   printf ("----   ----\n\n");
   
   for (y = -1; y < 35; y++)
       {
       if (jalali_leap_year (y))
          printf ("%4d   Yes\n", y);
       else
          printf ("%4d   No\n", y);   
       }
   
   printf ("\n");
   
   for (y = 990; y < 1025; y++)
       {
       if (jalali_leap_year (y))
          printf ("%4d   Yes\n", y);
       else
          printf ("%4d   No\n", y);
       }
   
   printf ("\nTest 2. Test valid date function.\n");
   printf ("  Jalali Date    Valid\n");
   printf ("Year  Month Day   Date\n");
   printf ("----- ----- ---   ----\n\n");
   
   print_util_1 (-1, 5, 5);
   print_util_1 (5, -1, 5);
   print_util_1 (5, 5, -1);
   print_util_1 (0, 5, 5);
   print_util_1 (5, 0, 5);
   print_util_1 (5, 5, 0);
   print_util_1 (1, 13, 1);
   print_util_1 (1, 1, 32);
   print_util_1 (1, 7, 31);
   print_util_1 (1, 12, 30);      /* valid, leap year */
   print_util_1 (1, 12, 31);
   print_util_1 (2, 12, 30);      /* invalid, common year */
   print_util_1 (32767, 12, 29);  /* valid */
   print_util_1 (32767, 12, 30);  /* invalid, 32767 mod 33 = 31, common */
   
   printf ("\nTest 3. Test month name functions.\n");
   printf ("Month   Month Name    Abbreviation\n");
   printf ("-----   -----------   ------------\n\n");
   
   for (m = -1; m < 15; m++)
       {
       printf ("%5d   %11s   %3s\n", m, jalali_month_name (m), 
               jalali_month_abbreviation (m));
       }
   
   printf ("\nTest 4. Test days in month function.\n");
   printf ("Year   Month   Days\n");
   printf ("----   -----   ----\n\n");
   
   y = 1;  /* leap year */
   
   for (m = -1; m < 15; m++)
       printf ("%4d   %5d   %4d\n", y, m, jalali_days_in_month (y, m));
       
   printf ("\n");
   
   y = 2; /* common year */
   
   for (m = -1; m < 15; m++)
       printf ("%4d   %5d   %4d\n", y, m, jalali_days_in_month (y, m));
   
   printf ("\nTest 5. Test JD to Jalali date conversion.\n");
   printf (" Western Date                 Jalali Date\n");
   printf ("Year Month Day   Julian Day   Year Month Day\n");
   printf ("---- ----- ---   ----------   ---- ----- ---\n\n");
   
   print_util_2 ( 622, 3, 17);
   print_util_2 ( 622, 3, 18);
   print_util_2 ( 622, 3, 21);
   print_util_2 (1079, 3, 15);
   print_util_2 (1993, 3, 20);
   print_util_2 (1993, 3, 21);
   print_util_2 (1993, 8,  4);

   printf ("\n");

   print_util_2 (1993,  3,  1);   
   print_util_2 (1993,  3, 21);
   print_util_2 (1993,  3, 31);
   print_util_2 (1993,  4, 21);
   print_util_2 (1993,  5, 22);
   print_util_2 (1993,  6, 22);
   print_util_2 (1993,  7, 23);
   print_util_2 (1993,  8, 23);
   print_util_2 (1993,  9, 23);
   print_util_2 (1993, 10, 23);
   print_util_2 (1993, 11, 22);
   print_util_2 (1993, 12, 22);
   print_util_2 (1994,  1, 21);
   print_util_2 (1994,  2, 20);
   print_util_2 (1994,  3, 21);

   printf ("\n");
   
   for (y = 1730; y < 2261; y += 10)
       print_util_2 (y, 3, 21);

   printf ("\n");
   
   for (jdl = 1948320L; jdl < 2454547L; jdl += 12053L)
       print_util_3 (jdl);

   printf ("\n");
   
   for (jdl = 1960370L; jdl < 1960375L; jdl++)
       print_util_3 (jdl);

   printf ("\n");

   jd = 13916218.0;   
   jdate = JD0_to_jalali_date (jd);
   printf ("%4s %5s %3s   %10.1lf  %5d %5d %3d\n", 
           blank, blank, blank, jd, 
           jdate.year, jdate.month, jdate.day);
           
   jd = 13916219.0;        
   jdate = JD0_to_jalali_date (jd);
   printf ("%4s %5s %3s   %10.1lf  %5d %5d %3d\n", 
           blank, blank, blank, jd, 
           jdate.year, jdate.month, jdate.day);        
 
   printf ("\nTest 6. Test Jalali date to JD# conversion.\n");
   printf (" Jalali Input                    Jalali Output\n");
   printf ("Year  Month Day    Julian Day   Year  Month Day\n");
   printf ("----- ----- ---   -----------   ----- ----- ---\n\n");
   
   print_util_4 (1, 1, 0);      /* error - invalid date */
   print_util_4 (1, 1, 1);
   print_util_4 (33, 1, 1);
   print_util_4 (66, 1, 1);
   print_util_4 (99, 1, 1);

   printf ("\n");
      
   for (y = 1353; y < 1387; y++)
       print_util_4 (y, 1, 1);
   
   printf ("\n");

   y = 1371;
   
   for (m = 1; m < 13; m++)
       {
       for (d = 1; d < jalali_days_in_month (y, m) + 1; d++)
           print_util_4 (y, m, d);
       }

   printf ("\n");
         
   print_util_4 (1372, 1, 1);
   print_util_4 (32767, 12, 29);
   print_util_4 (32767, 12, 30);

   printf ("\nEnd of Jalali calendar basic function tests.\n");
}

/* Auxiliary print routines for main () */

void print_util_1 (int y, int m, int d)
{
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
   
   if (valid_date_jalali (&date))
      printf ("%5d %5d %3d   Yes\n", y, m, d);
   else
      printf ("%5d %5d %3d   No\n", y, m, d);
      
   return;         
}

void print_util_2 (int y, int m, int d)
{
   double jd;
   struct DATE_INFO wdate, jdate;
   
   wdate.year = y;
   wdate.month = m;
   wdate.day = d;
 
   jd = date_to_JD0 (&wdate);
   jdate = JD0_to_jalali_date (jd);
   
   printf ("%4d %5d %3d   %10.1lf   %4d %5d %3d\n", 
           y, m, d, jd, jdate.year, jdate.month, jdate.day);
      
   return;         
}

void print_util_3 (long jdl)
{
   double jd;
   struct DATE_INFO wdate, jdate;
   
   jd = (double) jdl;
   jdate = JD0_to_jalali_date (jd);
   wdate = JD0_to_date (jd);
      
   printf ("%4d %5d %3d   %10.1lf   %4d %5d %3d\n", 
           wdate.year, wdate.month, wdate.day, jd, 
           jdate.year, jdate.month, jdate.day);
      
   return;         
}

void print_util_4 (int y, int m, int d)
{
   double jd;
   struct DATE_INFO date1, date2;
   
   date1.year = y;
   date1.month = m;
   date1.day = d;
 
   jd = jalali_date_to_JD0 (&date1);
   date2 = JD0_to_jalali_date (jd);
   
   printf ("%5d %5d %3d   %11.1lf   %5d %5d %3d\n", 
           y, m, d, jd, date2.year, date2.month, date2.day);
      
   return;         
}

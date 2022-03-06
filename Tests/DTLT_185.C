/* dtlt_185.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Program tests basic functions for the 'Positivist' calendar of
   Auguste Comte. 
   
   The calendar is described in Comte's 'System of Positive Polity',
   volume IV, London, 1877, pp. 116f, 346f.
   
   The Positivist calendar consists of 13 months, each of 28 days. The
   365th day of the year is a 'Complementary' day, which has no DOW and
   belongs to no month. It is epagomenal. Whenever the year is a leap
   year, an additional 'Leap' day, also epagomenal, is attached to the 
   year as the 366th day. The 'Leap' day has no DOW and belongs to no 
   month.

   The year is tied to the Gregorian year, so the Positivist leap year 
   rule is the Gregorian leap year rule.
   
   All days, including the 'extra' ones, are named. This flourish is 
   vaguely reminiscent of the Zoroastrian calendar. Comte's rigid and 
   encyclopedic systemization of virtually everything, coupled with 
   his literary and philosophic biases, would have doomed the calendar 
   to a well-deserved obscurity, even if it were not a 13-month system.
*/

#include <stdio.h>
#include <string.h>
#include "scdtl_2.h"
#include "positiv2.h"

void print_util_1 (int year);
void print_util_2 (int y, int m, int d);
void print_util_3 (int y, int m, int d);
void print_util_4 (long jdl);
void print_util_5 (int y, int m, int d);

void main (void)
{
   int m, d;
   long jdl;
   struct DATE_INFO date;
   
   printf ("Tests of basic functions for Comte's Positivist calendar.\n");
   printf ("Test 1. Positivist leap year.\n");
   printf ("Year    Class\n");
   printf ("-----   ------\n\n");
   
   print_util_1 (1000);  /* Julian year */
   print_util_1 (1582);  /* Julian year */
   print_util_1 (1583);
   print_util_1 (1584);
   print_util_1 (1588);
   print_util_1 (1592);
   print_util_1 (1596);
   print_util_1 (1600);
   print_util_1 (1601);
   print_util_1 (1700);
   print_util_1 (1800);
   print_util_1 (1900);
   print_util_1 (2000);
   print_util_1 (32764); /* last representable leap year */
   print_util_1 (32767); /* last representable year */

   printf ("\nTest 2. Test of DOW index function.\n");
   printf ("Positivist Date    DOW\n");
   printf ("Year  Month Day   Index   DOW Name\n");
   printf ("----- ----- ---   -----   ---------\n\n");

   for (d = 1; d < 9; d++)
       print_util_2 (1877, 1, d);
       
   printf ("\n");

   for (m = 1; m < 16; m++)    
       print_util_2 (2000, m, 1);
       
   printf ("\n");
   
   print_util_2 (1582, 10, 25);
   print_util_2 (1601, 2, 29);
   print_util_2 (1600, 14, 1);
   print_util_2 (1600, 14, 2);
   print_util_2 (1600, 15, 1);
   print_util_2 (1600, 15, 2);
   print_util_2 (1600, 16, 1);
   print_util_2 (32767, 14, 1);

   printf ("\nTest 3. Test of date validation function.\n");
   printf ("Positivist Date   Date\n");
   printf ("Year  Month Day   Valid\n");
   printf ("----- ----- ---   -----\n\n");

   for (d = -1; d < 30; d++)
       print_util_3 (1877, 1, d);
       
   printf ("\n");

   for (m = -1; m < 16; m++)
       print_util_3 (2000, m, 1);    /* leap year */
       
   printf ("\n");
   
   for (m = -1; m < 16; m++)
       print_util_3 (2001, m, 1);    /* common year */
   
   printf ("\n");
   
   print_util_3 (1582, 9, 1);
   print_util_3 (1582, 10, 25);   /* last invalid Julian date */
   print_util_3 (1582, 10, 26);   /* first valid Gregorian date */
   print_util_3 (1582, 11, 1);
   print_util_3 (1582, 12, 1);
   print_util_3 (1582, 13, 1);
   print_util_3 (1582, 13, 28);
   print_util_3 (1582, 14, 1);
   print_util_3 (1582, 15, 1);
   print_util_3 (1900, 16, 1);
   print_util_3 (1982, 13, 29);
   print_util_3 (1991, 15, 1);
   print_util_3 (-2000, 1, 1);
   print_util_3 (1877, 14, 2);

   printf ("\n");
   
   print_util_3 (32764, 15, 1);   /* last representable leap year date */
   print_util_3 (32767, 14, 1);   /* last representable date */

   printf ("\nTest 4. Test days-in-month function.\n");
   printf ("Month   Days\n");
   printf ("-----   ----\n\n");
   
   for (m = -1; m < 17; m++)
       printf ("%5d   %4d\n", m, positivist_days_in_month (m));

   printf ("\nTest 5. Month names.\n");
   printf ("Month   Name\n");
   printf ("-----   --------------------\n\n");
   
   for (m = -1; m < 17; m++)
       printf ("%5d   %20s\n", m, positivist_month_name (m));
       
   printf ("\nTest 6. Day names.\n");
   printf ("Common year - 1999.\n");
   printf ("Month   Day   Name\n");
   printf ("-----   ---   ------------------------------\n\n");
   
   for (m = 1; m < 15; m++)
       {
       for (d = 1; d < positivist_days_in_month (m) + 1; d++)
           {
           date.year = 1999;
           date.month = m;
           date.day = d;
           printf ("%5d   %3d   %30s\n", m, d, positivist_day_name (&date));
           }
       }   
   
   printf ("\n");
   
   printf ("Leap year - 2000.\n");
   printf ("Month   Day   Name\n");
   printf ("-----   ---   ------------------------------\n\n");
   
   for (m = 1; m < 16; m++)
       {
       for (d = 1; d < positivist_days_in_month (m) + 1; d++)
           {
           date.year = 2000;
           date.month = m;
           date.day = d;
           printf ("%5d   %3d   %30s\n", m, d, positivist_day_name (&date));
           }
       }   

   printf ("\nTest 7. Test Julian Day # to date conversion function.\n");
   printf ("                  Gregorian        Positivist\n");
   printf ("Julian Day #   Year  Month Day   Year  Month Day\n");
   printf ("------------   ----- ----- ---   ----- ----- ---\n\n");

   for (jdl = 2299160L; jdl < 2299172L; jdl++)
       print_util_4 (jdl);
       
   printf ("\n");
   
   for (jdl = 2450084L; jdl < 2450451L; jdl++)
       print_util_4 (jdl);
   
   printf ("\nTest 8. Test date to Julian Day # conversion function.\n");
   printf ("  Positivist                        Gregorian\n");
   printf ("Year  Month Day   Julian Day #   Year  Month Day\n");
   printf ("----- ----- ---   ------------   ----- ----- ---\n\n");

   for (d = 25; d < 29; d++)
       print_util_5 (1582, 10, d);

   for (d = 1; d < 10; d++)
       print_util_5 (1582, 11, d);   
   
   printf ("\n");
   
   for (m = 1; m < 14; m++)
       {
       for (d = 1; d < 29; d++)
           print_util_5 (1996, m, d);
       }   
       
   print_util_5 (1996, 14, 1);
   print_util_5 (1996, 15, 1);
   print_util_5 (1997, 1, 1);
   
   printf ("\nEnd of tests of basic functions for Positivist calendar.\n");
   
   return;
}

/* Auxiliary print functions */

void print_util_1 (int year)
{
   if (positivist_leap_year (year))
      printf ("%5d   Leap\n", year);
   else
      printf ("%5d   Common\n", year);
      
   return;      
}

void print_util_2 (int y, int m, int d)
{
   char buff [10];
   int dow;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
   
   dow = positivist_DOW_index (&date);

   if (dow == -1)
      strcpy (buff, "Error");
   else
      {
      if (dow == 7)
         strcpy (buff, "Compl day");
      else
         {
         if (dow == 8)
            strcpy (buff, "Leap day");
         else
            strcpy (buff, day_of_week_name (dow));   
         }   
      }   
   
   printf ("%5d %5d %3d   %5d   %9s\n", y, m, d, dow, buff);
   
   return;
}

void print_util_3 (int y, int m, int d)
{
   char buff [10];
   int status;
   struct DATE_INFO date;
   
   date.year = y;
   date.month = m;
   date.day = d;
   
   status = valid_date_positivist (&date);

   if (status == 0)
      strcpy (buff, "No");
   else
      strcpy (buff, "Yes");
         
   printf ("%5d %5d %3d   %3s\n", y, m, d, buff);
   
   return;
}

void print_util_4 (long jdl)
{
   double jd;
   struct DATE_INFO pdate, gdate;
   
   jd = (double) jdl;
   pdate = JD0_to_positivist_date (jd);
   gdate = JD0_to_date (jd);
   printf ("%12.1lf   %5d %5d %3d   %5d %5d %3d\n", 
           jd, gdate.year, gdate.month, gdate.day,
           pdate.year, pdate.month, pdate.day);
   
   return;
}

void print_util_5 (int y, int m, int d)
{
   double jd;
   struct DATE_INFO pdate, gdate;
   
   pdate.year = y;
   pdate.month = m;
   pdate.day = d;
   jd = positivist_date_to_JD0 (&pdate);
   gdate = JD0_to_date (jd);
   
   printf ("%5d %5d %3d   %12.1lf   %5d %5d %3d\n", 
            pdate.year, pdate.month, pdate.day, jd, 
            gdate.year, gdate.month, gdate.day);
   
   return;   
}

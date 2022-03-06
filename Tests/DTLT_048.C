/* dtlt_048.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Brute force check of the routines for converting Julian Day number to
   calendar date (day, month and year). The range of JD numbers examined
   is 0 (noon, 1 January 4713 B.C.) to 2,447,893 (noon, 1 January 1990).

   This routine starts with JD 0, and increments by one day in a loop.
   Within the loop, the JD number is translated into its equivalent
   calendar date, and the date is checked against the immediately
   prior date. Any discrepancy from unit increments is reported.

   There is only one legitimate discrepancy, when 4 October 1582 (JD
   number 2299160) is immediately followed by 15 October 1582, marking
   the inception of the Gregorian calendar reform.

*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   long jdl;
   double jd;
   struct DATE_INFO date, last;
   void process_error (struct DATE_INFO *last, struct DATE_INFO *date);

   last.year = -4712;
   last.month = 1;
   last.day = 0;
      
   printf ("Brute force test of Julian Day number to date conversion.\n\n");
   
   for (jdl = 0L; jdl < 2447894L; jdl++)
       {
       jd = (double) jdl;
       date = JD0_to_date (jd);

       if (date.year == last.year)
          {
          if (date.month == last.month)
             {
             if (date.day == last.day + 1)
                last.day = date.day;
             else
                process_error (&last, &date);
             }
          else
             {
             if (date.month == last.month + 1)
                {
                last.day = 1;
                last.month = date.month;
                }
             else
                process_error (&last, &date);
             }
          }
       else
          {
          if (date.year == last.year + 1)
             {
             last.day = 1;
             last.month = 1;
             last.year = date.year;

             if (date.year % 100 == 0)
                printf ("Starting on year : %5d\n", date.year);
             }
          else
             process_error (&last, &date);
          }
       }

   printf ("\nEnd of brute force check of Julian Day conversion test.\n");

   return;
}

void process_error (struct DATE_INFO *last, struct DATE_INFO *date)
{
   printf ("\nDiscrepancy detected.\n");
   printf ("Last date : %5d %02d %02d\n", 
           last->year, last->month, last->day);
   printf ("This date : %5d %02d %02d\n\n", 
           date->year, date->month, date->day);

   last->year = date->year;
   last->month = date->month;
   last->day = date->day;

   return;
}

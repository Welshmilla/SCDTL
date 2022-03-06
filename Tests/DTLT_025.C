/* dtlt_025.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for Fliegel and van Flandern date / Julian Day number 
   conversion routines.
   
   Tests for years which are actually correctly converted by the
   Fliegel and van Flandern routines. 
*/

#include <stdio.h>
#include "scdtl_2.h"

long datetodn (struct DATE_INFO *date);
struct DATE_INFO dntodate (long DN);
void print_utility (struct DATE_INFO *date);

void main (void)
{
   struct DATE_INFO date;
   
   printf ("\nTest of Fliegel and van Flandern conversion routines.\n\n");
   printf ("1. Show 29 FEB 200 and 29 FEB 300 should exist and do not.\n");
   printf ("The errors leave years between with a 0 offset from actual.\n");
   printf ("------ Date ------      DSB          A1968       (D - A) \n");
   printf ("Year   Month   Day   Julian Day   Julian Day   Difference\n");
   printf ("----   -----   ---   ----------   ----------   ----------\n\n");
   
   date.year  = 200;
   date.month = 2;

   for (date.day = 26; date.day < 30; date.day++)
       print_utility (&date);
       
   date.year  = 200;
   date.month = 3;

   for (date.day = 1; date.day < 4; date.day++)
       print_utility (&date);

   printf ("\n");
       
   date.year  = 300;
   date.month = 2;

   for (date.day = 26; date.day < 30; date.day++)
       print_utility (&date);
       
   date.year  = 300;
   date.month = 3;

   for (date.day = 1; date.day < 4; date.day++)
       print_utility (&date);    
          
   printf ("\nEnd of Fliegel and van Flandern conversion tests.\n");
   
   return;       
}

void print_utility (struct DATE_INFO *date)
{
   double jd;
   long jdl, diff;
   
   jd = date_to_JD0 (date);
   jdl = datetodn (date);
   diff = (long) jd - jdl;
   printf ("%4d     %02d     %02d   %10.1lf   %10ld   %10ld\n",
           date->year, date->month, date->day, jd, jdl, diff);
           
   return;        
}

/* 
 * Date To Day Number
 * Modified from Fliegel and van Flandern (1968)
 * as in: Explanatory Supplement to the Astronomical Almanac
 * University Science Books, Mill Valley, 1992
 * ISBN 0-935702-68-7. Chapter 12, Section 92
 */
 
long datetodn (struct DATE_INFO *date)
{
   int Year, Month, Day;
   long A, B;

   Year  = date->year;
   Month = date->month;
   Day   = date->day;

   A = (Year + 4800);
   B = (Month - 14) / 12;
  
   return ((1461 * (A + B)) >> 2)
         + ((367 * (Month - 2 - 12 * B)) / 12 )
         - (3 * ((A + 100 + B) / 100) >> 2)
         + (Day - 32075L);
}

/*
 * Day Number to Date
 * Modified from Fliegel and van Flandern (1968)
 * as in: Explanatory Supplement to the Astronomical Almanac
 * University Science Books, Mill Valley, 1992
 * ISBN 0-935702-68-7. Chapter 12, Section 92
 */
 
struct DATE_INFO dntodate (long DN)
{
   long A, B, C, D, Day, Month, Year;
   struct DATE_INFO Result;

   Year = 0L;
  
   A = DN + 68569L;
   B = (A << 2 ) / 146097L;
   A -= ((146097L * B + 3) >> 2);
   C = (4000 * (A +1)) / 1461001L;
   A -= ((1461 * C) >> 2);
   A +=31;
   D = (80 * A) / 2447;
   Day = A - (2447 * D) / 80;
   A = D / 11;
  
/* if above D < 11, A is set to 0 causing divide error: */
  
   if (A > 0) 
      Month = D + 2 - (12 / A);
   else 
      Month = D + 2;

   Year = 100 * (B - 49) + C + A;

   Result.year   = (int) Year;
   Result.month  = (int) Month;
   Result.day    = (int) Day;

   return (Result);
}

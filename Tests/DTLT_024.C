/* dtlt_024.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for Fliegel and van Flandern routines which convert dates
   to Julian Day numbers. Shows that these routines produce errors for
   virtually all dates in the Julian calendar.
   
*/

#include <stdio.h>
#include "scdtl_2.h"

long datetodn (struct DATE_INFO *date);
struct DATE_INFO dntodate (long DN);

void main (void)
{
   long jdl;
   int val_j, val_g;
   struct DATE_INFO date;
   
   printf ("\nTest of Fliegel and van Flandern conversion routines.\n\n");
   printf ("1. First and most basic test - does it zero?\n\n");
   
   date.year  = -4712;
   date.month = 1;
   date.day   = 1;
   jdl = datetodn (&date);
   printf ("Year : %5d   Month : %02d   Day : %02d   JD# : %ld\n",
           date.year, date.month, date.day, jdl);
           
   jdl = 0L;
   date = dntodate (jdl);
   printf ("Year : %5d   Month : %02d   Day : %02d   JD# : %ld\n",
           date.year, date.month, date.day, jdl);         
   
   printf ("\n2. Test of datetodn for years -4712 to -4700.\n\n");
   printf ("------- Date ------                Julian Day\n");
   printf ("Year    Month   Day   Julian Day      - 38   \n");
   printf ("-----   -----   ---   ----------   ----------\n\n");

   date.month = 1;
   date.day   = 1;
      
   for (date.year = -4712; date.year < -4698; date.year++)
       {
       jdl = datetodn (&date);
       printf ("%5d    %2d      %2d   %10ld   %10ld\n", 
               date.year, date.month, date.day, jdl, (jdl - 38L));
       }
       
   printf ("\n3. Test of FEB-MAR boundary for years divisible by 100.\n\n");
   printf ("------- Date ------   Juln.   Greg.\n");
   printf ("Year    Month   Day   Valid   Valid   Julian Day\n");
   printf ("-----   -----   ---   -----   -----   ----------\n\n");
   
   for (date.year = -4800; date.year < 4801; date.year += 100)
       {
       date.month = 2;
       date.day = 29;
       jdl = datetodn (&date);
       jdl -= 1L;
       date = dntodate (jdl);
       val_j = valid_date_julian (&date);
       val_g = valid_date_gregorian (&date);
       printf ("%5d     %2d     %2d     %1d       %1d     %10ld\n", 
               date.year, date.month, date.day, val_j, val_g, jdl);
               
       jdl += 1L;
       date = dntodate (jdl);
       val_j = valid_date_julian (&date);
       val_g = valid_date_gregorian (&date);
       printf ("%5d     %2d     %2d     %1d       %1d     %10ld\n", 
               date.year, date.month, date.day, val_j, val_g, jdl);
               
       jdl += 1L;
       date = dntodate (jdl);
       val_j = valid_date_julian (&date);
       val_g = valid_date_gregorian (&date);
       printf ("%5d     %2d     %2d     %1d       %1d     %10ld\n\n", 
               date.year, date.month, date.day, val_j, val_g, jdl);
       }
       
   printf ("\n4. Test of Julian-Gregorian date boundary, OCT 1582.\n\n");
   printf ("------- Date ------   Juln.   Greg.\n");
   printf ("Year    Month   Day   Valid   Valid   Julian Day\n");
   printf ("-----   -----   ---   -----   -----   ----------\n\n");
   
   date.year = 1582;
   date.month = 10;
   
   for (date.day = 1; date.day < 32; date.day++)
       {
       jdl = datetodn (&date);
       val_j = valid_date_julian (&date);
       val_g = valid_date_gregorian (&date);
       printf ("%5d     %2d     %2d     %1d       %1d     %10ld\n", 
               date.year, date.month, date.day, val_j, val_g, jdl);
       }
       
   printf ("\nEnd of Fliegel and van Flandern conversion tests.\n");
   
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

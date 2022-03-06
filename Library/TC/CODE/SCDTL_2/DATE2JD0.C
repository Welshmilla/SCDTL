/* date2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
    
   Returns the Julian Day number (JD#) for a given date in the Western
   (Julian and Gregorian) calendar, given as day, month and year. Returns 
   valid numbers for dates in both the Julian and Gregorian calendars.
   
   Valid inputs are:
   
   1. Julian calendar    : from 01 JAN -4712 to 04 OCT  1582.
   2. Gregorian calendar : from 15 OCT  1582 to 31 DEC 32767.

   INPUTS:
   1. d, a DATE_INFO structure containing the date. The lower year limit 
      is set by the definition of the Julian Day number. The upper year 
      limit is set by INT_MAX.
   
   OUTPUTS:
   1. Returned by routine, type double, representing the Julian Day number 
      for the given input date.
      
   NOTES:
   1. The algorithm is a standard Gregorian proleptic calendar conversion
      routine. The earliest occurrence in the literature of a similar 
      routine for 'small' machines found to date is one published by
      Michael Erlewine, 'Manual of Computer Programming for Astrologers', 
      page 40. The Erlewine code is in BASIC and the algorithm is credited 
      to a 'Richard C. Singleton', but no work is cited. The BASIC code 
      was apparently intended to operate for Julian calendar dates as well, 
      perhaps due to confusion regarding the proper application of proleptic 
      routines. Several bugs caused incorrect returns for Julian dates.
   
   2. The fractional part returned is zero, meaning noon of the given date.
   
   3. This routine does not validate the input date. This routine intercepts 
      dates from 05 OCT 1582 to 14 OCT 1582, which do not exist in the 
      Gregorian calendar, and sets them to the first valid date in the 
      Gregorian calendar, 15 OCT 1582. The last valid date in the Julian 
      calendar is 04 OCT 1582. 
   
   4. There are two conventions for denoting 'year' in the Western 
      calendar. The 'astronomical' convention uses '0' as an ordinal number,
      and counts the year before A.D. 1 as A.D. 0, while the 'historical' 
      convention counts the year before A.D. 1 as 1 B.C.
      
      The formula for converting the two conventions for years 'n' B.C. is:
   
      n B.C. = - (n - 1)    or      -n = (n + 1) B.C.
      
      Thus, 4713 B.C. (historical) is -4712 (astronomical). This routine 
      necessarily uses the astronomical convention.
*/

#include <math.h>
#include "scdtl_1.h"

double date_to_JD0 (struct DATE_INFO *d)
{
   double jd, x, d1, m1, y1;
   int d2, m2, y2;
   
   d2 = d->day;
   m2 = d->month;
   y2 = d->year;

   if (y2 == 1582)
      {
      if (m2 == 10)
         {
         if (d2 > 4 && d2 < 15)
            d2 = 15;
         }
      }

   d1 = (double) d2;
   m1 = (double) m2;
   y1 = (double) y2;

   x = 12 * (y1 + 4800) + m1 - 3;
   jd = (2 * (x - floor (x / 12) * 12) + 7 + (365 * x)) / 12;
   jd = floor (jd) + d1 + floor (x / 48) - 32083;

   if (jd > 2299170L)
      jd = jd + floor (x / 4800) - floor (x / 1200) + 38;

   return (jd);
}

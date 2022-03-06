/* jd02greg.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the DATE_INFO date for a given Julian Day number (type double).
   Valid only for dates within the Gregorian calendar system (15 OCT 1582 
   and after, or JD >= 2299161).   
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to a date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date 
      corresponding to the Julian Day number input.
   
   NOTES:
   1. The algorithm is a standard proleptic Gregorian calendar routine. 
      The first such routine to receive wide attention is probably the 
      FORTRAN subroutine by Henry F. Fliegel and Thomas C. Van Flandern, 
      CACM, v 11, n 10, OCT 1968, page 657.

   2. This routine assumes a fractional part of zero, meaning noon of the 
      given date.

   3. For dates prior to 15 OCT 1582 (JD <= 2299160), use the routine 
      JD0_to_julian (), which returns dates within the Julian calendar 
      system.
      
   4. This routine does not validate the input.   
*/

#include <math.h>
#include "scdtl_2.h"
                    
struct DATE_INFO JD0_to_gregorian (double jd)
{
   double q, n, x;
   double d, m, y;
   struct DATE_INFO date;

   q = floor (jd + 0.5) + 68569.0;
   n = floor (4 * q / 146097.0);
   q -= floor ((146097.0 * n + 3) / 4);
   x = floor (4000 * (q + 1) / 1461001.0);
   q -= floor (1461 * x / 4) + 31;
   m = floor (80 * q / 2447);
   d = q - floor (2447 * m / 80);
   q = floor (m / 11);
   m += 2 - 12 * q;
   y = 100 * (n - 49) + x + q;

   date.year = (int) y;
   date.month = (int) m;
   date.day = (int) d;

   return (date);
}

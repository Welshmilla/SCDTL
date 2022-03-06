/* jd02grep.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the Gregorian proleptic calendar date a given Julian Day 
   number (type double).
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to a Gregorian
      proleptic calendar date. Valid values are 'jd' >= 0.0;
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the 
      Gregorian proleptic calendar date corresponding to the Julian 
      Day number input.
   
   NOTES:
   1. The algorithm is similar to the FORTRAN subroutine by Henry F. 
      Fliegel and Thomas C. Van Flandern, CACM, v 11, n 10, OCT 1968, 
      page 657.

   2. This routine assumes a fractional part of zero, meaning noon of 
      the given date.

   3. This routine does not validate the input. It will calculate
      Gregorian proleptic calendar dates past the Julian Day zero 
      point.
      
   4. This routine is EXACTLY the same routine as the one in this series
      named 'JD0_to_gregorian ()', which is used as a utility by the
      'JD0_to_date ()' routine for Gregorian era dates only.
      
      This routine is duplicated here under a new name solely for the
      purpose of providng a complete set of proleptic calendar routines
      within the scope of "scdtl_6.h", so that proleptic calendar 
      applications can use ONE header file for all relevant routines.
*/

#include <math.h>
#include "scdtl_6.h"
                    
struct DATE_INFO JD0_to_gregorian_proleptic (double jd)
{
   struct DATE_INFO date;
   double x, n, it;
   double d, m, y;

   x = floor (jd + 0.5) + 68569L;
   n = floor (4 * x / 146097L);
   x = x - floor ( (146097L * n + 3) / 4);
   it = floor (4000 * (x + 1) / 1461001L);
   x = x - floor (1461 * it / 4) + 31;
   m = floor (80 * x / 2447);
   d = x - floor (2447 * m / 80);
   x = floor (m / 11);
   m = m + 2 - 12 * x;
   y = 100 * (n - 49) + it + x;

   date.year = (int) y;
   date.month = (int) m;
   date.day = (int) d;

   return (date);
}

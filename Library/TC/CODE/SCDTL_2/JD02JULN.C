/* jd02juln.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the DATE_INFO date for a given Julian Day number (type double).
   Valid only for dates within the Julian calendar system, i.e., prior to 
   the Gregorian calendar system (04 OCT 1582 and before, or JD <= 2299160),
   and not prior to 01 JAN -4712 (JD 0).
   
   INPUTS:
   1. jd, type double, representing the Julian Day number of the desired 
      date. Valid inputs are 0.0 through 2299160.0 .
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the date 
      corresponding to the Julian Day number input.
   
   NOTES:
   1. Julian Day 0.0 is noon, 01 January -4712. 
   
   2. This routine assumes a fractional part of zero, meaning noon of the 
      given date. 
   
   3. For dates within the Gregorian calendar system (JD >= 2299161), use
      the routine in this series, 'JD0_to_gregorian ()'.
      
   4. This routine does not validate the input.   
*/

#include <math.h>
#include "scdtl_2.h"

struct DATE_INFO JD0_to_julian (double jd)
{
   struct DATE_INFO date;
   int d, m, y, stop;
   double jd0, diff;
   int days_in_month [12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

   y = (int) floor (((jd - 1721423.0) / 365.25) + 1.0);

   stop = 0;

   while (!stop)
         {
         jd0 = year_to_jan_0_JD0 (y);
         diff = jd - jd0;
         
         if (diff <= 0)
            y--;
         else
            stop = 1;
         }
   
   if (julian_leap_year (y) )
      days_in_month [1]++;

   m = 0;
   stop = 0;
      
   while (!stop)
         {
         if (diff > (double) days_in_month [m])
            {
            diff -= (double) days_in_month [m];
            m++;
            }
         else
            {
            d = (int) diff;
            m++;
            stop = 1;
            }
         }

   date.day = d;
   date.month = m;
   date.year = y;
         
   return (date);
}

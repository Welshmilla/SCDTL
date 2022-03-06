/* idbl2dur.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a type double to an elapsed time, expressed as an
   ISO_DURATION structure.
   
   INPUTS:
   1. diff, type double, assumed to be the difference between two Julian 
      Day numbers. Valid values are greater than or equal to zero.
      
   OUTPUTS:
   1. Returned by routine, an ISO_DURATION structure containing the integer
      part of the input as a DATE_INFO structure (year, month and day), 
      using a standard year of 360 days, a standard month of 30 days and
      a unit day. The fractional part of the input is contained as a
      time, expressed as a TIME_INFO structure (hours, minutes and seconds).
   
   NOTES:
   1. The routine intercepts negative values of the input 'diff' and 
      converts them to positive numbers by inverting the sign. No
      other validation is performed, and no warning is issued in this
      case.
      
   2. This routine converts a difference between two Julian day numbers,
      expressed as a type double, into a duration of elapsed time, expressed
      as an ISO_DURATION structure. To convert a Julian Day number to its 
      equivalent date and time, use the ISO_DATE_TIME structure and the
      routine in this series, 'iso_double_to_date_time ()'.
      
   3. The number of significant digits carried for type double can affect
      the conversion from type double. In some cases, the time can be 
      converted to a value with 60 seconds, by the rounding process required
      to handle the variation. This can occur in 2 situations:
      
      3.1. A time of (h, m, 0) is converted as (h, m-1, 60)
      3.2. A time of (h, 0, 0) is converted as (h-1, 59, 60).
      
      In both cases, the proper number of units exist, and detection of the
      value of '60' in the seconds position is sufficient to correct the
      converted time by incrementing successively higher units. 
      
      This process of roll over terminates at the year level, where the 
      code looks ahead to see if the year is already at INT_MAX for the
      system. If it is, the year is NOT incremented, to avoid the roll over
      into negative values (assuming two's complement representation). In
      actual practice, this situation should not arise with legitimate 
      values.

   4. The maximum value of year is pegged at INT_MAX. The value of 'diff'
      can be arbitrarily large, and exceed this value. E.g., the Julian Day
      number of 13689325 is equivalent to A.D. 31 December 32767. On a 
      16-bit integer system, no JD# can legitimately be larger. This 
      practical restriction does not prevent 'type double' values of 
      this magnitude from being generated or used as arguments.
*/

#include <limits.h>
#include "scdtl_2.h"
#include "iso_2.h"

struct ISO_DURATION iso_double_to_duration (double diff)
{
   double jd1, jd0, frac;
   double h, m, s;
   long jdl, yl, ml, dl, rem;
   long hl, mnl, sl, max_int;
   struct ISO_DURATION dur;
   
   jd1 = diff;
   
   if (jd1 < 0.0)
      jd1 = -jd1;

   jdl = (long) jd1;
   jd0 = (double) jdl;
   frac = jd1 - jd0;

   h = frac * 24.0;
   hl = (long) h;
   frac = h - ((double) hl);
   m = frac * 60.0;
   mnl = (long) m;
   frac = m - ((double) mnl);
   s = frac * 60.0 + 0.5;
   sl = (long) s;
   dur.time.hours = (int) hl;
   dur.time.minutes = (int) mnl;
   dur.time.seconds = (int) sl;

   if (dur.time.seconds == 60)
      {
      dur.time.seconds = 0;
      dur.time.minutes++;
      }
   
   if (dur.time.minutes == 60)
      {
      dur.time.minutes = 0;
      dur.time.hours++;
      }

   yl = jdl / 360L;
   max_int = (long) INT_MAX;
   
   if (yl > max_int)
      yl = max_int;
      
   rem = long_mod (jdl, 360L);
   ml = rem / 30L;
   dl = long_mod (rem, 30L);
   dur.date.year = (int) yl;
   dur.date.month = (int) ml;
   dur.date.day = (int) dl;

   if (dur.time.hours >= 24)
      {
      dur.time.hours = 0;
      dur.date.day++;
      }
      
   if (dur.date.day >= 30)
      {
      dur.date.day = 0;
      dur.date.month++;
      }   
      
   if (dur.date.month >= 12)
      {
      dur.date.month = 0;
      
      if (dur.date.year != INT_MAX)
         dur.date.year++;
      }   
      
   return (dur);     
}

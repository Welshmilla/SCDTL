/* frac2tm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a type double fraction, which can be used in operations with 
   Julian Day numbers, into a TIME_INFO time-of-day in the form of integer
   hours, minutes and seconds.

   INPUTS:
   1. frac, type double, a fraction representing the displacement from zero
      (noon) as a fraction of time of day in the Julian Day numbers system.
      Valid values are from -0.5 to +0.5.
   
   OUTPUTS:
   1. Returned by routine, a TIME_INFO structure containing the time
      of day represented by the displacement fraction, frac. 
   
   NOTES:
   1. The input fraction represents the time of day for use with Julian
      Day numbers. The fraction is actually a DISPLACEMENT from zero.
      The Julian Day begins at noon. Therefore, a given date day, N, is
      represented by JD numbers from (N - 1).5 to N.5, and values from
      N.5 to N.9999 ... represent hours before noon of day (N + 1), while
      values from N.0 to N.4999 ... represent hours after noon of day N.
      
      To be useful with Julian Day numbers, the time input by this
      routine is a displacement from noon, with values between -0.5 and +0.5.
      Values from -0.5 to 0.0 represent hours before noon, and values from
      0.0 to +0.5 represent hours after noon. This displacement is normally
      added directly to a Julian Day number with zero fraction (noon), to 
      produce a single JD number representing both date and time of day.
      
      E.g., for the day represented by JD number 100, 100.0 is noon. The 
      hour of 3 p.m. is represented by 100.125, while the hour of 9 a.m. 
      of the same day is represented by 99.875. The displacement for 3 p.m. 
      is +0.125, and the displacement for 9 a.m. is -0.125 .
      
   2. The use of a 24-hour clock is assumed throughout. The convention is
      used that 00:00:00 represents midnight. The alternate convention of
      24:00:00 as midnight is specifically prohibited.
   
   3. The input is assumed to be in the correct range. No validation is
      performed. Use the function 'JD_time_part ()' to obtain a correctly
      scaled input fraction from a 'raw' Julian Day number.
      
   4. The final code block checks 't.seconds' for a value of 60, and rolls
      over the higher units. In 721 of the 86400 seconds of the day, this
      situation actually does occur. There are two types of cases:
      
      4.1. A time of the form (h, m, 0) is converted as (h, m - 1, 60),
      4.2. A time of the form (h, 0, 0) is converted as (h - 1, 59, 60).
      
      These conversion anomalies are the consequence of loss of significant
      digits, and are detected by the value of '60' for 't.seconds'. This
      anomaly does not occur for the case of t.hours = 23 and t.minutes = 59,
      so the problem of roll-over into date units does not occur.
*/

#include "timeinfo.h"

struct TIME_INFO fraction_to_time (double frac)
{
   struct TIME_INFO t;
   double f, h, m, s;
   long hl, ml, sl;
 
   f = frac + 0.5;
   h = f * 24.0;
   hl = (long) h;
   f = h - ((double) hl);
   m = f * 60.0;
   ml = (long) m;
   f = m - ((double) ml);
   s = f * 60.0 + 0.5;
   sl = (long) s;
   
   t.hours = (int) hl;
   t.minutes = (int) ml;
   t.seconds = (int) sl;

   if (t.seconds == 60)
      {
      t.seconds = 0;
      t.minutes++;
      }
   
   if (t.minutes == 60)
      {
      t.minutes = 0;
      t.hours++;
      }
   
   if (t.hours == 24)
      t.hours = 0;
 
   return (t);
}

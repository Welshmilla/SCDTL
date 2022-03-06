/* tm2frac.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a TIME_INFO time-of-day, consisting of hours, minutes and 
   seconds, to a type double fraction, which can be used in operations 
   with Julian Day numbers. The fraction is a displacement from zero 
   (noon).

   INPUTS:
   1. t, pointer to a TIME_INFO structure containing the time of day 
      to be converted to a fractional displacement. Valid values are:
      
      t.hours   : 0 through 23
      t.minutes : 0 through 59
      t.seconds : 0 through 59
   
      Note that the convention of allowing 'seconds' to have the value
      of 60 or 61, to allow for 'leap seconds', is specifically prohibited.
      
   OUTPUTS:
   1. Returned by routine, type double, a fraction representing the time 
      of day as a displacement from zero (noon). Values range from -0.5 
      to +0.5.
   
   NOTES:
   1. The output fraction represents the time of day for use with Julian
      Day numbers. The fraction is actually a DISPLACEMENT from zero.
      The Julian Day begins at noon. Therefore, a given date day, N, is
      represented by JD numbers from (N - 1).5 to N.5. Thus, values from
      N.5 to N.9999 ... represent hours before noon of day (N + 1), while
      values from N.0 to N.4999 ... represent hours after noon of day N.
      
      To be useful with Julian Day numbers, the time returned by this
      routine is a displacement from noon, with values between -0.5 and +0.5.
      Values from -0.5 to 0.0 represent hours before noon, and values from
      0.0 to +0.5 represent hours after noon. This displacement can be added
      directly to a Julian Day number with zero fractional part (noon), to 
      produce a single JD number representing both date and time of day.
      
      E.g., for the day represented by JD number 100, 100.0 is noon. The 
      hour of 3 p.m. is represented by 100.125, while the hour of 9 a.m. of
      the same day is represented by 99.875. The displacement for 3 p.m. is 
      +0.125, and the displacement for 9 a.m. is -0.125 .
      
   2. The use of a 24-hour clock is assumed throughout. The convention is 
      used that 00:00:00 represents midnight. The alternate convention of
      24:00:00 as midnight is specifically prohibited.
      
   3. The input is not validated. Use the function 'valid_time_24 ()'
      in this series to validate TIME_INFO structure values, prior to 
      calling this routine.
*/

#include "timeinfo.h"

double time_to_fraction (struct TIME_INFO *t)
{
   double frac, h, m, s;
   
   h = (double) (t->hours);
   m = (double) (t->minutes);
   s = (double) (t->seconds);
   
   h /= 24.0;
   m /= 1440.0;
   s /= 86400.0;
   
   frac = (h + m + s) - 0.5;
   
   return (frac);
}

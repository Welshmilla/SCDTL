/* hrdec2tm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Utility to convert time expressed as decimal hours to the same time,
   expressed as a TIME_INFO structure, in an hours-minutes-seconds (HMS) 
   format.
   
   INPUTS:
   1. x, the time of day in decimal hours.
   
   OUTPUTS:
   1. Returned by routine, a TIME_INFO structure containing the same 
      time, expressed in hours-minutes-seconds format.
   
   NOTES:
   1. Negative arguments are converted to positive arguments. This routine 
      is intended for use with actual clock times, not time differences.
      
   2. Seconds are rounded to the nearest full second.
   
   3. This routine assumes a 24-hour clock. Hours greater than 23 are
      converted to 0.
      
   4. This routine essentially reverses the operation performed by the
      routine 'time_to_decimal_hours ()' in this series.   
*/

#include "timeinfo.h"

struct TIME_INFO hours_decimal_to_time (double x)
{
   double frac, hh, mm, ss;
   struct TIME_INFO time;
   
   frac = x;
   
   if (frac < 0.0)
      frac = -frac;

   hh = (double) ((long) frac);
   frac -= hh;
   frac *= 60.0;
   mm = (double) ((long) frac);
   frac -= mm;
   frac *= 60.0;
   ss = (double) ((long) frac);
   frac -= ss;
      
   time.hours = (int) hh;
   time.minutes = (int) mm;
   time.seconds = (int) ss;
   
   if (frac > 0.5)
      time.seconds++;
      
   if (time.seconds > 59)
      {
      time.seconds = 0;
      time.minutes++;
      }
      
   if (time.minutes > 59)
      {
      time.minutes = 0;
      time.hours++;
      }

   if (time.hours > 23)
      time.hours = 0;
         
   return (time);   
}


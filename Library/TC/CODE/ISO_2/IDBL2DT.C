/* idbl2dt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
      
   Routine converts a type double to a date and time, combined as an
   ISO_DATE_TIME structure.
   
   INPUTS:
   1. jd, type double, assumed to be a Julian Day number. Valid values
      are greater than or equal to zero.
      
   OUTPUTS:
   1. Returned by routine, an ISO_DATE_TIME structure containing the date
      as a DATE_INFO structure (year, month and day) and the time as a
      TIME_INFO structure (hours, minutes and seconds).
   
   NOTES:
   1. The routine intercepts negative values of the input 'jd' and 
      converts them to positive numbers by inverting the sign. No
      other validation is performed, and no warning is issued in this
      case.
      
   2. This routine converts a Julian Day number to its equivalent date
      and time. To convert a difference between two Julian day numbers,
      expressed as a type double, into a duration of elapsed time, use
      the ISO_DURATION structure and the routine 'iso_double_to_duration ()'.
*/

#include "scdtl_2.h"
#include "iso_2.h"

struct ISO_DATE_TIME iso_double_to_date_time (double jd)
{
   double jd1, frac, jd0;
   struct ISO_DATE_TIME dt;

   jd1 = jd;
   
   if (jd1 < 0.0)
      jd1 = -jd1;
      
   jd0 = JD_date_part (jd1);
   dt.date = JD0_to_date (jd0);
   frac = JD_time_part (jd1);
   dt.time = fraction_to_time (frac);
   
   return (dt);
}

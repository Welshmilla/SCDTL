/* jd02date.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a Julian Day number (JD#) to a corresponding date in the
   Western (Julian and Gregorian) calendar system.
   
   The range of valid input is 0.0 to 13689325.0, which is the JD# 
   for the last valid Western calendar date representable in the SCDTL 
   system, 31 December 32767.
   
   INPUTS:
   1. jd, type double, the Julian Day number for the desired date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date 
      corresponding to the Julian Day number input.
   
   NOTES:
   1. The Julian Day number is assumed to have a fractional part of zero,
      indicating noon on the indicated date.

   2. The 'magic number' of 2299160 is the Julian Day number for 04 OCT 1582,
      the last valid day of the Julian calendar, and serves to distinguish
      usage between the Julian and Gregorian calendars in this routine.
*/

#include "scdtl_2.h"

struct DATE_INFO JD0_to_date (double jd)
{
   if ( (long) (jd) > 2299160L)
      return (JD0_to_gregorian (jd));
   else
      return (JD0_to_julian (jd));      
}

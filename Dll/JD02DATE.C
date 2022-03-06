/* jd02date.c

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+

	Converts a Julian Day (JD) number to a corresponding date. The conversion
	is valid for any date in either the Julian or Gregorian calendars.
   
   The range of valid input is 0 to x, where 'x' is the largest double value
   which can be converted to the largest integer value for a year on the 
   system in use. For a 16-bit integer, the largest year which can be 
   accomodated is 32767, giving a last valid date of 31 DEC 32767, which
	implies a maximum input value of      .
   
   INPUTS:
   1. jd, type double, the Julian Day number for the desired date.
   
   OUTPUTS:
   1. return value, type DATE_INFO, the date corresponding to the 
		Julian Day number which was input.
   
   NOTES:
   1. The Julian Day number is assumed to have a fractional part of zero,
      indicating noon on the indicated date.

   2. The 'magic number' of 2299160 is the Julian Day number for 04 OCT 1582,
      the last valid day of the Julian calendar, and serves to distinguish
      usage between Julian and Gregorian calendars in this routine.
*/

#include "scdtl_2.h"

struct DATE_INFO WINAPI JD0_to_date (double jd)
{
   if ( (long) (jd) > 2299160L)
      return (JD0_to_gregorian (jd));
   else
      return (JD0_to_julian (jd));      
}


/* jd02greg.c

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+
   
   Returns the DATE_INFO date for a given Julian Day number (type double).
   Valid only for dates within the Gregorian calendar system (15 OCT 1582 
   and after, or JD >= 2299161).   
   
	INPUTS:
   1. jd, double, the Julian Day number to convert to a date.
   
   OUTPUTS:
   1. return value, DATE_INFO date corresponding to the Julian Day number 
      which was input.
   
   NOTES:
   1. The algorithm is essentially the standard FORTRAN subroutine by 
      Henry F. Fliegel and Thomas C. Van Flandern, CACM, v 11, n 10, 
		OCT 1968, page 657.

   2. This routine assumes a fractional part of zero, meaning noon of the 
      given date.

   3. For dates prior to 15 OCT 1582 (JD <= 2299160), use the routine 
      JD0_to_julian (), which returns dates within the Julian calendar system.
*/

#include <math.h>
#include "scdtl_2.h"

struct DATE_INFO WINAPI JD0_to_gregorian (double jd)
{
   struct DATE_INFO date;
   double l, n, it;
   double d, m, y;

   l = floor (jd + 0.5) + 68569L;
   n = floor (4 * l / 146097L);
   l = l - floor ( (146097L * n + 3) / 4);
	it = floor (4000 * (l + 1) / 1461001L);
	l = l - floor (1461 * it / 4) + 31;
	m = floor (80 * l / 2447);
	d = l - floor (2447 * m / 80);
	l = floor (m / 11);
	m = m + 2 - 12 * l;
	y = 100 * (n - 49) + it + l;

	date.year = (int) y;
	date.month = (int) m;
	date.day = (int) d;

	return date;
}


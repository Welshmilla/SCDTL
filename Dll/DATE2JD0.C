/* date2jd0.c

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+

	Returns the Julian Day (JD) number for a given date (day, month and year).
	Returns valid numbers for dates in both Julian and Gregorian calendars.
   
   Valid inputs are:
   
   1. Julian calendar    : from 01 JAN -4712 (JDN 0) to 04 OCT 1582.
	2. Gregorian calendar : from 15 OCT 1582 to 31 DEC 32767.

   INPUTS:
   1. d, DATE_INFO date. The lower limit is set by the definition of the
      Julian Day number. The upper limit is set by the maximum value of
      a signed integer (typically 2^15 - 1, for a 16-bit integer).
   
   OUTPUTS:
	1. return value, double, representing the Julian Day number for the
		given date.

	NOTES:
	1. Based on Michael Erlewine, 'Manual of Computer Programming for
		Astrologers', page 40. Erlewine code is in BASIC. Algorithm
		credited to Richard C. Singleton, no work cited.

	2. The fractional part returned is zero, meaning noon of the given date.

	3. Routine intercepts the dates from 05 OCT 1582 to 14 OCT 1582,
		which do not exist in the Gregorian calendar, and sets them to the
		first valid date in the Gregorian calendar, 15 OCT 1582. The last
		valid date in the Julian calendar is 04 OCT 1582, the first valid
		date in the Gregorian calendar is 15 OCT 1582.

	4. The original Erlewine code contained bugs which caused invalid
		returns for pre-Gregorian dates.

	5. The common calendar does not recognize a year 0. The
		correspondence used is:

		Julian calendar year     Integer representation
		--------------------     ----------------------------------
			  A.D. N                        N, in general
			  A.D. 2                        2
			  A.D. 1                        1
			  1 B.C.                        0
			  2 B.C.                       -1
			  3 B.C.                       -2
			  N B.C.                       - (N - 1), in general
*/

#include <math.h>
#include "scdtl_1.h"

double WINAPI date_to_JD0 (struct DATE_INFO *d)
{
	double jd, x, d1, m1, y1;
	int d2, m2, y2;

	d2 = d->day;
	m2 = d->month;
	y2 = d->year;

	if (y2 == 1582)
		{
		if (m2 == 10)
			{
			if (d2 > 4 && d2 < 15)
				d2 = 15;
			}
		}

	d1 = (double) d2;
	m1 = (double) m2;
	y1 = (double) y2;

	x = 12 * (y1 + 4800) + m1 - 3;
	jd = (2 * (x - floor (x / 12) * 12) + 7 + (365 * x)) / 12;
	jd = floor (jd) + d1 + floor (x / 48) - 32083;

	if (jd > 2299170L)
		jd = jd + floor (x / 4800) - floor (x / 1200) + 38;

	return jd;
}


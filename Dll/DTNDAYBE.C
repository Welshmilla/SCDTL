/* dtndaybe.c

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+

	Returns the date which occurs N days before a given input date.

	INPUTS:
	1. n, type double, the number of days to subtract from the given date.
   2. d, pointer to DATE_INFO, the date from which the days are subtracted.
   
   OUTPUTS:
   1. return value, DATE_INFO date which occurs 'n' days before 'd'.

   NOTES:
   1. The number 'n' is assumed to be positive, to reflect days in the
      past relative to 'd'. The number 'n' may be negative, however,
      in which case the routine will work properly, but return a date
      after the date 'd'. Use the routine 'date_N_days_after_date'
		to return dates after a given date.
      
   2. The accuracy of the result is limited by the accuracy of the type
      double, which can produce incorrect results for very large values
      of 'n'.
      
   3. The routine functions properly for values in both the Gregorian and
      Julian calendar systems, for dates on or after 01 JAN -4712 (JD 0).
      
   4. The value of 'n' may include a fractional part. The given input date
   is converted to Julian Day value with a fractional part of zero, 
   indicating noon. The value of 'n' is subtracted from this value, so the
   date returned by the routine reflects a displacement including time of
   day.
   
	Thus, 'n' of 0.5 displaces the Julian Day to midnight of the same day,
   while 'n' of 0.6 displaces the Julian Day to late the previous day.
*/

#include "scdtl_2.h"

struct DATE_INFO WINAPI date_N_days_before_date (double n, struct DATE_INFO *d)
{
	double jd;

	jd = date_to_JD0 (d);
	jd -= n;

	return (JD0_to_date (jd));
}


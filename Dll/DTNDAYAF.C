/* dtndayaf.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
	+-------------------------------------------+
   
   Returns the date which occurs N days after a given input date.

   INPUTS:
   1. n, type double, the number of days to add to the given input date.
   2. d, pointer to DATE_INFO, the given date to which the days are added.
   
   OUTPUTS:
   1. return value, DATE_INFO date which occurs 'n' days after 'd'.
   
   NOTES:
   1. The number 'n' is assumed to be positive, to reflect days in the
      future relative to 'd'. The number 'n' may be negative, however,
      in which case the routine will work properly, but return a date
      prior to the date 'd'. Use the routine 'date_N_days_before_date'
		to return dates prior to a given date.
      
   2. The accuracy of the result is limited by the accuracy of the type
      double, which can produce incorrect results for very large values
      of 'n'.

   3. The routine functions properly for values in both the Gregorian and
      Julian calendar systems, for dates on or after 01 JAN -4712 (JD 0).
      
   4. The value of 'n' may include a fractional part. The given input date
      is converted to a Julian Day number with a fractional part of zero,
      indicating noon. The value of 'n' is added to this value, so the date
      returned reflects a displacement including time of day. 
      
      Thus, 'n' of 0.5 displaces the Julian Day to midnight of the next day,
      while 'n' of 0.4 displaces the Julian Day to late the same day.
*/

#include "scdtl_2.h"

struct DATE_INFO WINAPI date_N_days_after_date (double n, struct DATE_INFO *d)
{
   double jd;
   
   jd = date_to_JD0 (d);
   jd += n;

   return (JD0_to_date (jd));
}


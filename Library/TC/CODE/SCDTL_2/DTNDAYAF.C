/* dtndayaf.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date which occurs 'N' days after a given date.

   INPUTS:
   1. n, type double, the number of days to add to the given input date.
   2. d, pointer to a DATE_INFO structure containing the given date to 
      which the days are added.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date 
      which occurs 'n' days after 'd'.
   
   NOTES:
   1. The number 'n' is assumed to be positive, to reflect days in the
      future relative to 'd'. The number 'n' may be negative, however,
      in which case the routine will work properly, but return a date
      prior to the date 'd'. Use the routine 'date_N_days_before_date ()'
      to return dates prior to a given date.
      
   2. Be aware that combinations of 'd' and 'n' can produce JD#'s which 
      are legitimate, but cannot be represented as valid dates in the 
      SCDTL system, owing to the INT_MIN and INT_MAX limits on the value 
      of the year.
      
      Earliest date :  1 January -32767   JD# : -10247088
      Latest date   : 31 December 32767   JD# :  13689325
      
   3. The routine functions properly for values in both the Gregorian and
      Julian calendar systems, for dates on or after 01 January -4712.
      
   4. The value of 'n' may include a fractional part. The given input date
      is converted to a Julian Day number with a fractional part of zero,
      indicating noon. The value of 'n' is added to this value, so the date
      returned reflects a displacement including time of day. 
      
      Thus, 'n' of 0.49 displaces the JD# to late the same day,
      while 'n' of 0.51 displaces the JD# to early the next day.
*/

#include "scdtl_2.h"

struct DATE_INFO date_N_days_after_date (double n, struct DATE_INFO *d)
{
   double jd;
   
   jd = date_to_JD0 (d);
   jd += n;
   
   return (JD0_to_date (jd));
}

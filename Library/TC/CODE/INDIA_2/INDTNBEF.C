/* indtnbef.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the Indian civil calendar date which occurs N days before 
   a given input Indian civil date.

   INPUTS:
   1. n, type double, the number of days to subtract from the given date.
   
   2. d, pointer to a DATE_INFO structure, containing the date from which 
      the days are subtracted.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date 
      which occurs 'n' days before 'd'.
   
   NOTES:
   1. The number 'n' is assumed to be positive, to reflect days in the
      past relative to 'd'. The number 'n' may be negative, however,
      in which case the routine will work properly, but return a date
      after the date 'd'. To return dates after a given date, use the 
      routine 'indian_date_N_days_after_date'.
      
   2. The accuracy of the result is limited by the accuracy of the type
      double, which can produce incorrect results for very large values
      of 'n'.
      
   3. Input and output dates are in the Indian civil calendar system.
      
   4. The value of 'n' may include a fractional part. The given input date
      is converted to Julian Day value with a fractional part of zero, 
      indicating noon. The value of 'n' is subtracted from this value, so 
      the date returned by the routine reflects a displacement including 
      time of day.
   
      Thus, 'n' of 0.5 displaces the Julian Day to midnight of the same day,
      while 'n' of 0.6 displaces the Julian Day to late the previous day.
      
   5. The subtraction of 'n' from a date can result in a Julian Day number
      which represents dates which are invalid in the Indian civil calendar 
      system. Therefore, the routine tests for dates prior to the beginning 
      day of the selected epoch, and replaces any invalid prior date with 
      the date of the start of the epoch. No warning is issued in this case.
      
      The Julian day number 1749995 corresponds to the beginning of the 
      Saka Era.
*/

#include "india_2.h"

struct DATE_INFO indian_date_N_days_before_date 
                 (double n, struct DATE_INFO *d)
{
   double jd;
   const double jd0 = 1749995.0;
   
   jd = indian_date_to_JD0 (d);
   jd -= n;
   
   if (jd < jd0)
      jd = jd0;
      
   return (JD0_to_indian_date (jd) );
}

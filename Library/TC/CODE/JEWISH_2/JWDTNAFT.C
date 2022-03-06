/* jwdtnaft.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the Jewish date which occurs N days after a given input 
   Jewish date.

   INPUTS:
   1. n, type double, the number of days to add to the given input date.
   
   2. d, pointer to a DATE_INFO structure, containing the given date 
      to which the days are added.
   
   OUTPUTS:
   1. returned by routine, a DATE_INFO structure containing the date 
      which occurs 'n' days after 'd'.
   
   NOTES:
   1. The number 'n' is assumed to be positive, to reflect days in the
      future relative to 'd'. The number 'n' may be negative, however,
      in which case the routine will work properly, but return a date
      prior to the date 'd'. To return dates prior to a given date, use 
      the routine 'jewish_date_N_days_before_date'.
      
   2. The accuracy of the result is limited by the accuracy of the type
      double, which can produce incorrect results for very large values
      of 'n'.
    
   3. Input and output dates are in the Jewish calendar system. 
      
   4. The value of 'n' may include a fractional part. The given input date
      is converted to a Julian Day number with a fractional part of zero,
      indicating noon. The value of 'n' is added to this value, so the date
      returned reflects a displacement including time of day. 
      
      Thus, 'n' of 0.5 displaces the Julian Day to midnight of the next day,
      while 'n' of 0.4 displaces the Julian Day to late the same day.
      
   5. The addition of a negative 'n' to a date can result in a Julian Day 
      number which represents dates which are invalid in the Jewish 
      calendar system. Therefore, the routine tests for dates prior to 
      the beginning day of the selected epoch, and replaces any invalid 
      prior date with the date of the start of the epoch. No warning is 
      issued in this case.  The Julian Day number 347998 corresponds to
      07 OCT -3760, which is A.M. 1 Tishri 1, the Era of Creation.
*/

#include "jewish_2.h"

struct DATE_INFO jewish_date_N_days_after_date 
                 (double n, struct DATE_INFO *d)
{
   double jd;
   const double jd0 = 347998.0;
   
   jd = jewish_date_to_JD0 (d);
   jd += n;

   if (jd < jd0)
      jd = jd0;
   
   return (JD0_to_jewish_date (jd) );
}


      

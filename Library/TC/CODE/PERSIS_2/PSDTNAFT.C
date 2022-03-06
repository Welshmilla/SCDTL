/* psdtnaft.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the Persian Solar date which occurs N days after a given 
   input Persian Solar date.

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
      the routine 'persis_date_N_days_before_date'.
      
   2. The accuracy of the result is limited by the accuracy of the type
      double, which can produce incorrect results for very large values
      of 'n'.
    
   3. Input and output dates are in the Persian Solar calendar system. 
      
   4. The value of 'n' may include a fractional part. The given input date
      is converted to a Julian Day number with a fractional part of zero,
      indicating noon. The value of 'n' is added to this value, so the date
      returned reflects a displacement including time of day. 
      
      Thus, 'n' of 0.5 displaces the Julian Day to midnight of the next day,
      while 'n' of 0.4 displaces the Julian Day to late the same day.
      
   5. The addition of a positive 'n' to a date can result in a Julian Day 
      number which represents a date after the largest date which can be
      represented in the Persian Solar calendar system, and thus invalid.
      The addition of a negative 'n' to a date can result in a Julian Day 
      number which represents a date prior to the epoch of the Persian 
      Solar calendar system, and therefore invalid.
      
      The routine replaces dates earlier than the epoch with the epoch
      date (1/01/01), and dates after the largest representable date
      (32767/12/29) with that date. No warning is issued in either case, 
      and no other validation is performed.
*/

#include "persis_2.h"

struct DATE_INFO date_N_days_after_persis_date 
       (double n, struct DATE_INFO *date)
{
   double jd1, jd2;
   struct DATE_INFO date2;
   
   jd1 = persis_date_to_JD0 (date);
   jd2 = jd1 + n;
   
   if (jd2 > PS_LAST_JD)
      jd2 = PS_LAST_JD;
      
   if (jd2 < PS_FIRST_JD)
      jd2 = PS_FIRST_JD;
         
   date2 = JD0_to_persis_date (jd2);
   
   return (date2);
}

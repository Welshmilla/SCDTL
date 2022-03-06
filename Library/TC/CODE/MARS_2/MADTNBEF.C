/* madtnbef.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the Martian calendar date which occurs N days before a given 
   input Martian date.

   INPUTS:
   1. n, type double, the number of days to subtract from the given date.
   
   2. d, pointer to a DATE_INFO structure, containing the date from which 
      the days are subtracted.
   
   OUTPUTS:
   1. returned by routine, a DATE_INFO structure containing the date 
      which occurs 'n' days before 'd'.
   
   NOTES:
   1. The number 'n' is assumed to be positive, to reflect days in the
      past relative to 'd'. The number 'n' may be negative, however,
      in which case the routine will work properly, but return a date
      after the date 'd'. To return dates after a given date, use the 
      routine 'martian_date_N_days_after_date ()'.
      
   2. Input and output dates are in the Martian system.
      
   4. The value of 'n' may include a fractional part. The given input date
      is converted to a Martian Day value with a fractional part of zero, 
      indicating noon. The value of 'n' is subtracted from this value, so 
      the date returned by the routine reflects a displacement including 
      time of day.
   
      Thus, 'n' of 0.5 displaces the Martian Day to midnight of the same day,
      while 'n' of 0.6 displaces the Martian Day to late the previous day.
      
   5. The subtraction of a positive 'n' from a date can result in a Martian 
      Day number which represents a date which is invalid in the Martian 
      system. The subtraction of a negative 'n' from a date can result in 
      a Martian Day number which represents a date which is invalid in the 
      Martian system. Therefore, the routine tests for dates prior to the 
      beginning day of the Martian epoch, and replaces any invalid prior date 
      with the date of the start of the epoch. The routine tests for dates 
      after the last valid date in the Martian calendar, and replaces any 
      invalid later date with the date of the last valid date. No warning 
      is issued in these cases, and no other validation is performed. The
      first valid date is A.M. 1/1/1, MD# 1, and the last valid date is 
      A.M. 32767/12/56, MD# 21908000.
*/

#include "mars_2.h"

struct DATE_INFO martian_date_N_days_before_date 
                 (double n, struct DATE_INFO *d)
{
   double md;
   struct DATE_INFO date;
   
   md = martian_date_to_MD0 (d);
   md -= n;

   if (md < 1.0)
      md = 1.0;
      
   if (md > 21908000.0)
      md = 21908000.0;   

   date = MD0_to_martian_date (md);
         
   return (date);
}

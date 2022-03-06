/* madtnaft.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the Martian calendar date which occurs N days after a given 
   input Martian date.

   INPUTS:
   1. n, type double, the number of days to add to the given input date.
   
   2. d, pointer to a DATE_INFO structure, containing the given date 
      to which the days are added.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date 
      which occurs 'n' days after 'd'.
   
   NOTES:
   1. The number 'n' is assumed to be positive, to reflect days in the
      future relative to 'd'. The number 'n' may be negative, however,
      in which case the routine will work properly, but return a date
      prior to the date 'd'. To return dates prior to a given date, use 
      the routine 'martian_date_N_days_before_date ()'.
      
   2. Input and output dates are in the Martian system. 
      
   3. The value of 'n' may include a fractional part. The given input date
      is converted to a Martian Day number with a fractional part of zero,
      indicating noon. The value of 'n' is added to this value, so the date
      returned reflects a displacement including time of day. 
      
      Thus, 'n' of 0.5 displaces the Martian Day to midnight of the next day,
      while 'n' of 0.4 displaces the Martian Day to late the same day.
      
   4. The addition of a negative 'n' to a date can result in a Martian Day 
      number which represents a date which is invalid in the Martian system. 
      The addition of a positive 'n' to a date can result in a Martian Day
      number which represents a date which is invalid in the Martian system.
      Therefore, the routine tests for dates prior to the beginning day of 
      the Martian epoch, and after the last valid date, and replaces any 
      invalid prior date with the date of the start of the epoch, and any
      invalid later date with the date of the last valid date. No warning 
      is issued in these cases, and no other validation is performed. The
      beginning date is A.M. 1/1/1, MD# 1. The last date is A.M. 32767/12/56, 
      MD# 21908000.  
*/

#include "mars_2.h"

struct DATE_INFO martian_date_N_days_after_date 
                 (double n, struct DATE_INFO *d)
{
   double md;
   struct DATE_INFO date;
   
   md = martian_date_to_MD0 (d);
   md += n;

   if (md < 1.0)
      md = 1.0;
   
   if (md > 21908000.0)
      md = 21908000.0;

   date = MD0_to_martian_date (md);
         
   return (date);
}

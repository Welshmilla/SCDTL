/* dttm2jd.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Combines a date and a time of day into a complete Julian Day number, 
   with (possibly) non-zero fractional part. 
   
   INPUTS:
   1. d, pointer to a DATE_INFO structure containing the date.
   2. t, pointer to a TIME_INFO structure containing the time.
   
   OUTPUTS:
   1. Returned by routine, type double, a 'complete' Julian Day number, 
      including a (possibly) non-zero fractional part.
      
   NOTES:
   1. This function is the complement of the two functions, 
      'JD_date_part ()' and 'JD_time_part ()', which strip the date 
      and time out of a 'complete' JD number.
      
   2. This function operates by generating the proper 'JD0' (Julian Day
      number with zero fractional part, indicating noon), and generating
      a fraction, which represents that part of one day from which the 
      time is displaced from noon, and adding them together.
      
      E.g., if JD = 5.00 represents noon on Julian Day 5, then JD = 5.25
      represents 6 p.m. on that day, while JD = 4.75 represents 6 a.m.
      on that same day. The time is represented by the fraction 0.25
      in the first case, and the fraction -0.25 in the second case.
*/

#include "scdtl_2.h"

double date_and_time_to_JD (struct DATE_INFO *d, struct TIME_INFO *t)
{
   return (date_to_JD0 (d) + time_to_fraction (t) );
}

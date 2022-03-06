/* valtm_24.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Determines whether a time is valid within the 24-hour clock system.

   INPUTS:
   1. t, pointer to a TIME_INFO structure containing the time of day
      to be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, an integer indicating whether the
      input time is valid, as follows:
      
      0 = input time IS NOT valid in 24-hour clock system.
      1 = input time IS     valid in 24-hour clock system.
      
   NOTES:
   1. This routine assumes a 24-hour clock.
   
   2. This routine expressly rejects values greater than '59' for the
      unit of seconds. Hence, this routine expressly rejects times
      containing 'leap seconds'.
*/

#include "scdtl_2.h"

int valid_time_24 (struct TIME_INFO *t)
{
   int h, m, s;
   
   h = t->hours;
   m = t->minutes;
   s = t->seconds;
   
   if ( (h < 0) || (h > 23) )
      return (0);
      
   if ( (m < 0) || (m > 59) )
      return (0);
      
   if ( (s < 0) || (s > 59) )
      return (0);       
   
   return (1);
}

/* time2lng.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Stores the values in a TIME_INFO structure into a single 'type long'
   time stamp variable.
   
   INPUTS:
   1. time, a pointer to a TIME_INFO structure containing the time
      to be packed. Valid values of 'hours' are 0 - 23. Valid values
      of 'minutes' are 0 - 59. Valid values of 'seconds' are 0 - 59.
      
   OUTPUTS:
   1. Returned by routine, type long, the time stamp representation of 
      the time input.
      
   NOTES:
   1. Use the routine 'long_to_time ()' in this series to reverse the 
      packing procedure of this routine and obtain the original time.
      
   2. The input is not validated. In particular, negative values of
      'time' units may produce unpredictable results. Use the routine
      'valid_time_24 ()' to validate the input time.
*/

#include "timeinfo.h"

long time_to_long (struct TIME_INFO *time)
{
   long h, m, s, stamp;
   
   h = (long) (time->hours);
   m = (long) (time->minutes);
   s = (long) (time->seconds);
   
   stamp = s + (m * 100L) + (h * 10000L);
   
   return (stamp);
}

/* tm2hrdec.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to convert a time of day expressed as a TIME_INFO 
   structure formatted as hours-minutes-seconds (HMS) to the equivalent 
   value, formatted as decimal hours.
   
   INPUTS:
   1. t, a pointer to a TIME_INFO structure carrying the time in HMS 
      format.
   
   OUTPUTS:
   1. Returned by routine, the same time expressed as decimal hours.
   
   NOTES:
   1. The routine assumes a 24-hour clock, since 'a.m./p.m.' information
      is not carried by the TIME_INFO structure. E.g., the time of 12:15
      a.m. is assumed to be expressed as 00:15:00 in HMS format, and a
      value of 0.25 is output by this routine.
      
   2. This routine does not validate the inputs. Use the routine in this
      series 'valid_time_24 ()' to validate the input time.
      
   3. This routine essentially reverses the operation performed by the
      routine 'hours_decimal_to_time ()' in this series.
*/

#include "timeinfo.h"

double time_to_hours_decimal (struct TIME_INFO *t)
{
   double hh, mm, ss;
   
   hh = (double) t->hours;
   mm = (double) t->minutes / 60.0;
   ss = (double) t->seconds / 3600.0;
   hh = hh + mm + ss;
   
   return (hh);   
}

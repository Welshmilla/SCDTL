/* tm2hrdec.c

	+-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to convert a time expressed as a TIME_INFO structure
   of hours-minutes-seconds (HMS) to decimal hours.
   
   INPUTS:
   1. t, a pointer to a TIME_INFO structure carrying the time in HMS 
      format.
   
   OUTPUTS:
   1. Returned by routine, the same time expressed as decimal hours.
   
   NOTES:
   1. The routine assumes a 24-hour clock, since 'a.m./p.m.' information
      is not carried by the TIME_INFO structure. Exx: The time of 12:15
      a.m. is assumed to be expressed as 00:15:00 in HMS format, and is 
		converted to 0.25 by this routine.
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


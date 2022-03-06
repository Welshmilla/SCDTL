/* ide2per.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine builds an ISO_PERIOD structure, using the duration, expressed
   as an ISO_DURATION structure, and the end date/time, expressed as an 
   ISO_DATE_TIME structure. The begin date/time is calculated from the
   duration and the end date/time, and inserted into the ISO_PERIOD 
   structure.
   
   INPUTS:
   1. duration, a pointer to an ISO_DURATION structure containing the 
      'duration' elapsed time for an ISO_PERIOD structure.
      
   2. end, a pointer to an ISO_DATE_TIME structure containing the 
      'end' date/time for an ISO_PERIOD structure.
   
   OUTPUTS:
   1. Returned by routine, an ISO_PERIOD structure containing the 
      begin date/time calculated as a consequence of the other two 
      inputs, the duration and the end date/time.
      
   NOTES:
   1. If an item in the duration is negative, the sign of the item is 
      inverted, so that the calculated begin date/time falls before, 
      rather than after, the end date/time. No other validation is 
      performed, and no warning is issued in this case.
*/

#include "scdtl_2.h"
#include "iso_2.h"

struct ISO_PERIOD iso_duration_and_end_to_period 
                  (struct ISO_DURATION *duration, struct ISO_DATE_TIME *end)
{
   double jdb, jde, jdd;
   struct ISO_PERIOD p;
   
   p.end = *end;
   jde = iso_date_time_to_double (&(p.end));
   p.duration = *duration;
   
   if (p.duration.date.year < 0)
      p.duration.date.year = -p.duration.date.year;
   
   if (p.duration.date.month < 0)
      p.duration.date.month = -p.duration.date.month;
   
   if (p.duration.date.day < 0)
      p.duration.date.day = -p.duration.date.day;
   
   if (p.duration.time.hours < 0)
      p.duration.time.hours = -p.duration.time.hours;
   
   if (p.duration.time.minutes < 0)
      p.duration.time.minutes = -p.duration.time.minutes;
   
   if (p.duration.time.seconds < 0)
      p.duration.time.seconds = -p.duration.time.seconds;
   
   jdd = iso_duration_to_double (&(p.duration));
   
   if (jdd < 0.0)
      jdd = -jdd;
      
   jdb = jde - jdd;
   p.begin = iso_double_to_date_time (jdb);
   
   return (p);     
}

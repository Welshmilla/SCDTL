/* idur2dbl.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts an elapsed time, combined as an ISO_DURATION 
   structure, to a type double.
   
   INPUTS:
   1. duration, pointer to an ISO_DURATION structure containing the 
      elapsed days as a DATE_INFO structure (standard year, standard 
      month and day) and the elapsed time as a TIME_INFO structure 
      (hours, minutes and seconds).
      
   OUTPUTS:
   1. Returned by routine, type double, assumed to be the difference
      between two Julian Day numbers.
   
   NOTES:
   1. This routine converts a duration of elapsed time into a difference 
      between two Julian day numbers, expressed as a type double. To 
      convert a date and time to its equivalent Julian Day number, use
      the ISO_DATE_TIME structure and the routine in this series, 
      'iso_date_time_to_double ()'.
      
   2. Negative values of any units for either the 'date' or 'time' 
      portions of the duration are inverted to produce a positive value,
      prior to use. No other validation is performed, and no warning is 
      issued in this case.
      
   3. Note that the value returned by this routine is a difference 
      between two Julian Day numbers. Specifically, the fractional
      portion of this value is NOT a displacement from 0.0 (noon),
      as is the case with the 'time_to_fraction ()' routine.
*/

#include "scdtl_2.h"
#include "iso_2.h"

double iso_duration_to_double (struct ISO_DURATION *duration)
{
   double jdz, frac;
   struct DATE_INFO date;
   struct TIME_INFO time;
   
   date = duration->date;
   
   if (date.year < 0)
      date.year = -date.year;
      
   if (date.month < 0)
      date.month = -date.month;   
      
   if (date.day < 0)
      date.day = -date.day;
      
   jdz =  ((double) date.year) * 360.0;
   jdz += ((double) date.month) * 30.0;
   jdz += ((double) date.day);
   
   time = duration->time;
   
   if (time.hours < 0)
      time.hours = -time.hours;
      
   if (time.minutes < 0)
      time.minutes = -time.minutes;   
      
   if (time.seconds < 0)
      time.seconds = -time.seconds;
      
   frac =  ((double) time.hours) / 24.0;
   frac += ((double) time.minutes) / 1440.0;
   frac += ((double) time.seconds) / 86400.0;
      
   jdz += frac;
   
   return (jdz);     
}

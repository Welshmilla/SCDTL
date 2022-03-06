/* idt2dbl.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a date and time, combined as an ISO_DATE_TIME 
   structure, to a type double.
   
   INPUTS:
   1. dt, pointer to an ISO_DATE_TIME structure containing the date
      as a DATE_INFO structure (year, month and day) and the time as a
      TIME_INFO structure (hours, minutes and seconds).
      
   OUTPUTS:
   1. Returned by routine, type double, assumed to be a Julian Day number. 
   
   NOTES:
   1. This routine converts a date and time to its equivalent Julian Day 
      number. To convert a duration of elapsed time into a difference 
      between two Julian day numbers, expressed as a type double, use
      the ISO_DURATION structure and the routine 'iso_duration_to_double ()'.
*/

#include "scdtl_2.h"
#include "iso_2.h"

double iso_date_time_to_double (struct ISO_DATE_TIME *dt)
{
   double jd;
   struct DATE_INFO date;
   struct TIME_INFO time;
   
   date = dt->date;
   time = dt->time;
   
   jd = date_and_time_to_JD (&date, &time);
   
   return (jd);
}

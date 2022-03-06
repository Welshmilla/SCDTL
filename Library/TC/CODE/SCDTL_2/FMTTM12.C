/* fmttm12.c

   +-------------------------------------------+
   |   Copyright (C) 1998 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Formats a time of day to a string, assuming a 12-hour clock and a format
   of 'HH:MM:SS x.m.'. The separator is specifiable by input parameter.
   
   INPUTS:
   1. t, pointer to a TIME_INFO structure containing the time of day.
   2. sep, type char, the character to use for a separator.
   
   OUTPUTS:
   1. s, string containing the formatted time of day.
   
   NOTES:
   1. This routine does not validate the input.
   
   2. TIME_INFO times assume a 24-hour clock.
   
   3. This routine outputs a 12-hour clock. 
   
   4. Use routine 'format_time_24' to output a 24-hour clock.
   
   5. This routine assumes that the output space assigned is large
      enough to contain the result. The maximum string length returnable
      by this routine with valid input is 14 characters (12:59:59 a.m.),
      including the terminating null. The maximum string length returnable
      by this routine with invalid input is 26 characters 
      (-32767:-32767:-32767 a.m.), including the terminating null.
*/

#include <stdio.h>
#include <string.h>
#include "scdtl_2.h"

void format_time_12 (struct TIME_INFO *t, char sep, char *s)
{
   char suffix [5];
   int hours, minutes, seconds;
   
   hours = t->hours;
   minutes = t->minutes;
   seconds = t->seconds;
   
   if (hours > 11)
      strcpy (suffix, "p.m.");
   else
      strcpy (suffix, "a.m.");
      
   if (hours == 0)
      hours = 12;
      
   if (hours > 12)
      hours -= 12;

   sprintf (s, "%02d%c%02d%c%02d %s", hours, sep, minutes, sep, 
            seconds, suffix);
   
   return;
}

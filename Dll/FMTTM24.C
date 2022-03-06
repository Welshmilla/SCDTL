/* fmttm24.c

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+

	Formats a time of day to a string, assuming a 24-hour clock and a format
	of 'HH:MM:SS'. The separator is specifiable by input parameter.

	INPUTS:
	1. t, pointer to TIME_INFO, time of day.
	2. sep, type char, the character to use for a separator.

	OUTPUTS:
   1. s, string containing the formatted time of day.
   
   NOTES:
   1. TIME_INFO times assume a 24-hour clock.
   
   2. This routine outputs a 24-hour clock. 

   3. Use routine 'format_time_12' to output a 12-hour clock.
   
   4. This routine assumes that the output space assigned is large 
      enough to contain the result.
*/

#include <stdio.h>
#include <string.h>
#include "scdtl_2.h"

void WINAPI format_time_24 (struct TIME_INFO *t, char sep, char *s)
{
   int hours, minutes, seconds;
   
   hours = t->hours;
   minutes = t->minutes;
   seconds = t->seconds;

   sprintf (s, "%02d%c%02d%c%02d", hours, sep, minutes, sep, seconds);
   
   return;
}


/*
	Wrapper function for format_time_24 that returns the length of
	the returned string.
*/

size_t format_time_24_2 (struct TIME_INFO *t, char sep, char *s)
{
	format_time_24( t, sep, s );

	return strlen( s );
}

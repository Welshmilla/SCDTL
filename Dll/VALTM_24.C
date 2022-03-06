/* valtm_24.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Determines whether a time is valid within the 24-hour clock system.

   INPUTS:
   1. t, pointer to a TIME_INFO time.
   
   OUTPUTS:
   1. return value, integer:
      
      0 = input time is invalid in 24-hour clock system.
      1 = input time is   valid in 24-hour clock system.
      
   NOTES:
   1. This routine assumes a 24-hour clock.
*/

#include "scdtl_2.h"

int WINAPI valid_time_24 (struct TIME_INFO *t)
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


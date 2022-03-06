/* setstime.c

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+

	Sets the system time using the Windows API SetLocalTime.
	The time assumes the use of a 24-hour clock.

	INPUTS:
   1. t, pointer to TIME_INFO, the time.

   OUTPUTS:
	1. return value, integer indicating function success:
   
      0x00 = time set successfully.
      0xFF = time invalid (ignored).
   
   NOTES:
   1. This routine sets hundredths of a second to 0, therefore accuracy 
		is to one second.
      
   2. This routine does not validate the input.
*/

#include <windows.h>
#include "scdtl_1.h"

int set_system_time (struct TIME_INFO *t)
{
	SYSTEMTIME st;
	BOOL fTimeSet;
	int iRet;

	GetLocalTime( &st );

	st.wHour = t->hours;
	st.wMinute = t->minutes;
	st.wSecond = t->seconds;

	fTimeSet = SetLocalTime( &st );

	if ( fTimeSet = TRUE )
		iRet = 0;
	else
		iRet = 0xff;

	return iRet;
}


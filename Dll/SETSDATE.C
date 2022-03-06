/* setsdate.c

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+

	Sets the system date using the Windows API SetLocalTime.
	The date must fall between 01 JAN 1980 and 31 DEC 2099.

	INPUTS:
	1. d, pointer to DATE_INFO, the date.

	OUTPUTS:
	1. return value, integer indicating function success:

		0x00 = date set successfully.
		0xFF = date invalid (ignored).

	NOTES:
	1. The routine does not validate the input date.

	2. This routine is valid for Windows systems only.
*/

#include <windows.h>
#include "scdtl_1.h"

int set_system_date (struct DATE_INFO *d)
{
	SYSTEMTIME st;
	BOOL fTimeSet;
	int iRet;

	GetLocalTime( &st );

	st.wMonth = d->month;
	st.wDay = d->day;
	st.wYear = d->year;

	fTimeSet = SetLocalTime( &st );

	if ( fTimeSet = TRUE )
		iRet = 0;
	else
		iRet = 0xff;

	return iRet;
}


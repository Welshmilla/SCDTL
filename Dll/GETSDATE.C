/* getsdate.c

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+

	Obtains the DOS system date, using DOS interrupt 0x21, function 0x2A
	(Get date).

	INPUTS:
	1. None

	OUTPUTS:
	1. return value, DATE_INFO structure containing the current system date.

	NOTES:
	1. This function is defined for DOS systems only. It is NOT portable
		to non-DOS systems, in general.
*/

#include <windows.h>
#include "scdtl_1.h"

struct DATE_INFO WINAPI get_system_date (void)
{
	SYSTEMTIME st;
	struct DATE_INFO d;

	GetLocalTime( &st );

	d.month= st.wMonth;
	d.day = st.wDay;
	d.year = st.wYear;

	return d;
}


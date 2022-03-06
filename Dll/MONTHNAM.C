/* monthnam.c

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+

	Returns the name of the month of the year for an integer in the range
	of 1 to 12 representing the month number. The month name is in English.

	INPUTS:
	1. month_index, integer representing the month, as:

		 1 = January    5 = May           9 = September
		 2 = February   6 = June         10 = October
		 3 = March      7 = July         11 = November
		 4 = April      8 = August       12 = December

	OUTPUTS:
	1. return value, string, which is the corresponding name for the month
		number.

	NOTES:
	1. Returns NULL for months outside the 1 - 12 range.
*/

#include <stdio.h>
#include <string.h>
#include "scdtl_2.h"

char * WINAPI month_name (int month_index)
{
	char *month_table [12] = {"January", "February", "March", "April",
									  "May", "June", "July", "August", "September",
									  "October", "November", "December"
									 };

	if ( (month_index < 1) || (month_index > 12) )
		return NULL;

	return (month_table [month_index - 1]);
}


/*
	Wrapper function for month_name that returns the length of
	the returned string.
*/

size_t month_name_2 (int month_index, char *name)
{
	size_t len = 0;
	char *pname;

	pname = month_name( month_index );

	if ( pname )
	{
		strcpy( name, pname );
		len = strlen( name );
	}

	return len;
}

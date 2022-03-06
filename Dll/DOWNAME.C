/* downame.c

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+

	  Returns the name of the day of the week for a given numeric index.

	  INPUTS:
	  1. day_index, integer value coding the day of the week, as follows:

		  0 = Sunday
		  1 = Monday
		  2 = Tuesday
		  3 = Wednesday
		  4 = Thursday
		  5 = Friday
		  6 = Saturday

	OUTPUTS:
	1. return value, string containing the name of the day of the week
		which corresponds to the input index.

	NOTES:
	1. Returns NULL for indices outside the valid range of 0 - 6.

	2. Use the function 'day_of_week_index' to obtain the index for a
		given date in the Gregorian calendar system. Use the function
		'day_of_week_index_JD0' to obtain the same index for a date in the
		Julian or Gregorian calendar systems.

	3. Sufficient space must be allocated in the calling routine to hold the
		string returned by this function. The longest day name is 'Wednesday'
		which contains 9 characters, so the allocated area must allow for
		10 characters, including the terminating null.
*/

#include <stdio.h>
#include <string.h>

char *day_of_week_name (int day_index)
{
	char *DOW_table [7] = {"Sunday", "Monday", "Tuesday", "Wednesday",
								  "Thursday", "Friday", "Saturday"
								 };

	if (day_index < 0 || day_index > 6)
		return NULL;

	return DOW_table [day_index];
}



/*
	Wrapper function for day_of_week_name that returns the length of
	the returned string.
*/

size_t day_of_week_name_2 (int day_index, char *dow_name)
{
	int len = 0;
	char *pname;

	pname = day_of_week_name( day_index );

	if ( pname )
	{
		strcpy( dow_name, pname );
		size_t len = strlen( dow_name );
	}

	return len;
}


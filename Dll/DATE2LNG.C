/* C

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+

	Stores the values in a DATE_INFO structure into a single 'type long'
	date stamp variable.

	INPUTS:
	1. date, a pointer to a DATE_INFO structure containing the date
		to be stamped. Valid values for 'year' are integers. Valid
		values for 'month' are 1 - 12. Valid values for 'day' are 1 - 31.

	OUTPUTS:
	1. Returned by routine, type long, the date stamp representation
		of the date input.

	NOTES:
	1. Use the routine 'long_to_date ()' in this series to reverse the
		packing procedure of this routine and obtain the original date.
*/

#include "dateinfo.h"

long date_to_long (struct DATE_INFO *date)
{
	int neg;
	long y, m, d, stamp;

	y = (long) (date->year);
	m = (long) (date->month);
	d = (long) (date->day);
	neg = 0;

	if (y < 0L)
		{
		neg = 1;
		y = -y;
		}

	stamp = d + (m * 100L) + (y * 10000L);

	if (neg)
		stamp = -stamp;

	return (stamp);
}


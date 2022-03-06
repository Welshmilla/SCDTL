/* yr2j0jd0.c

	+-------------------------------------------+
	|   Copyright (C) 1995 by Lance W. Latham.  |
	|         All rights reserved.              |
	+-------------------------------------------+

	Returns the Julian Day number of "January 0" for a given year.
	(This is 31 DEC of the prior year). Valid for all dates in the
	Julian Day number system (01 JAN -4712 to 31 DEC 32767, for a 16-bit
	integer year).

	INPUTS:
	1. year, type int, the year for which the Julian Day number is desired.

	OUTPUTS:
	1. Returned by routine, type double, the Julian Day number of
		'January 0' of the input year.

	NOTES:
	1. Astronomical usage differs from common usage with regard to
		numbering years. There is no year 0 in common usage, therefore
		a given year 'N' B.C. in common usage is year (- N + 1) in the
		astronomical usage. Example: 4713 B.C. is -4712.

	2. Original BASIC code from Dr. Louis Baker, personal communication.
		Algorithm from a book by Peter Duffet-Smith, according to Baker.

	3. Fractional part of JD number returned is zero, indicating noon on
		the date.

	4. Routine can also be used as a utility in converting dates to and
		from JD numbers.

	5. 'January 0' for a given year is a starting point for JD number
		calculations for that year.
*/

#include <math.h>
#include "scdtl_2.h"

double WINAPI year_to_jan_0_JD0 (int year)
{
	int aux1, aux2;
	double jd;

	aux1 = (year - 1) / 100;
	aux2 = 2 - aux1 + (aux1 / 4);

	if (year < 1583)
		aux2 = 0;

	jd = (double) aux2 + floor (365.25 * (year - 1)) + 1721423.0;

	return (jd);
}


/* yr2j0jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return the Julian Day number of 'January 0' 
   for a given year (31 December of the prior year). Valid for all 
   years in the Western calendar from -4712 to 32767.

   INPUTS:
   1. year, type int, the year for which the Julian Day number is desired.
   
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number of 
      'January 0' of the input year. 
      
   NOTES:
   1. 'Astronomical' usage differs from 'historical' usage with regard to 
      numbering years. There is no year 0 in historical usage, therefore 
      a given year 'N' B.C. in historical usage is year (- N + 1) in the
      astronomical usage. Example: 4713 B.C. is -4712.

   2. This routine does not validate the inputs.
   
   3. Fractional part of JD number returned is zero, indicating noon on 
      the date.
   
   4. Routine can also be used as a utility in converting dates to and 
      from JD numbers.
      
   5. 'January 0' for a given year is a starting point for JD number
      calculations for that year.  
*/

#include <math.h>

double year_to_jan_0_JD0 (int year)
{
   double jd;
   int x, y;
   
   x = (year - 1) / 100;
   
   if (year < 1583)
      y = 0;
   else   
      y = 2 - x + (x / 4);
   
   jd = (double) y + floor (365.25 * (double) (year - 1)) + 1721423.0;
    
   return (jd);
}

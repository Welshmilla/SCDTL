/* poleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns an indicator whether a given year is a leap year
   in the Positivist calendar. 
   
   INPUTS:
   1. year, type int, the number of the year in the Positivist calendar. 
      Valid values are 1583 through INT_MAX (32767).
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the input 
      year is a leap year in the Positivist calendar. Value are:
      
      0 = the year is a common year in the Positivist calendar
      1 = the year is a leap   year in the Positivist calendar
      
   NOTES:
   1. The routine uses the Gregorian calendar leap year rule, since
      the numbering of years in the Positivist calendar follows the 
      Gregorian calendar model.
*/

#include "scdtl_2.h"

int positivist_leap_year (int year)
{
   return (gregorian_leap_year (year));
}

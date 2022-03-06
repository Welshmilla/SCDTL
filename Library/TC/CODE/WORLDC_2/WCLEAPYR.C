/* wcleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns an indicator for a leap year in The World Calendar (WC)
   system. 
   
   INPUTS:
   1. year, type int, the year, in The World Calendar system. Valid
      values are integers in the range 1583 to 32767.
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the year is a
      leap year in The World Calendar system, as follows:
      
      0, year IS NOT a leap year in The World Calendar system
      1, year IS     a leap year in The World Calendar system
   
   NOTES:
   1. The World Calendar is considered to use the Gregorian leap year
      rule.
      
   2. This routine returns '0' for years less than 1583. No other 
      validation is performed.   

*/

#include "scdtl_2.h"

int wc_leap_year (int year)
{
   if (year < 1583)
      return (0);
      
   if (gregorian_leap_year (year))
      return (1);
   else
      return (0);      
}

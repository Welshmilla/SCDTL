/* alleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns an indicator for a leap year in the Alexandrian calendar system.
   
   INPUTS:
   1. year, type int, the year, in the Alexandrian calendar system. Valid
      values are positive integers, (> 0).
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the year is a
      leap year in the Alexandrian calendar system, as follows:
      
      0, year IS NOT a leap year in the Alexandrian calendar system
      1, year IS     a leap year in the Alexandrian calendar system
   
   NOTES:
   1. The Alexandrian calendar considers every fourth year to be a leap
      year, using the Alexandrian calendar rule, in which the third year
      of every four is considered to be the leap year. Thus, leap years
      are years 3, 7, 11, etc.
      
   2. This routine returns '0' for years less than 1. No other validation
      is performed, and no warning is issued in this case.

*/

int alexandrian_leap_year (int year)
{
   if (year < 1)
      return (0);
      
   if ((year % 4) == 3)
      return (1);
   else
      return (0);      
}

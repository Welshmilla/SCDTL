/* etleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns an indicator for a leap year in the Ethiopian calendar system.
   
   INPUTS:
   1. year, type int, the year, in the Ethiopian calendar system. Valid
      values are positive integers, (> 0).
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the year is a
      leap year in the Ethiopian calendar system, as follows:
      
      0, year IS NOT a leap year in the Ethiopian calendar system
      1, year IS     a leap year in the Ethiopain calendar system
   
   NOTES:
   1. The Ethiopian calendar considers every fourth year to be a leap
      year, using the Alexandrian calendar rule.
      
   2. This routine returns '0' for years less than 1. No other validation
      is performed.   

   3. Parise indicates that the leap year occurs every fourth year, 
      beginning with the epoch, so that leap years are years 4, 8, 12, etc.
      Hatcher indicates that leap years occur every fourth year, beginning
      with the third year, so that leap years are years 3, 7, 11, etc.
      This routine uses the Hatcher definition, to preserve consistency
      with the Hatcher equations, used for JD/date conversions.
*/

int ethiopian_leap_year (int year)
{
   if (year < 1)
      return (0);
      
   if ((year % 4) == 3)
      return (1);
   else
      return (0);      
}

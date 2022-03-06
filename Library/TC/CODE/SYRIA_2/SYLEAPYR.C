/* syleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine determines whether a year is a leap year in the
   Syrian calendar system.
   
   INPUTS:
   1. year, type int, the year to be examined.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the year
      is a leap year in the Syrian calendar system:
      
      0 = year IS NOT a leap year in the Syrian calendar system
      1 = year IS     a leap year in the Syrian calendar system
   
   NOTES:
   1. This routine does not validate the input. 

   2. This routine assumes the Syrian calendar. Leap years are those
      for which modulo 4 division yields a remainder of 3 (e.g. 3, 7, 
      11, etc.).
*/

int syrian_leap_year (int year)
{
   if ((year % 4) == 3)
      return (1);
   else
      return (0);
}

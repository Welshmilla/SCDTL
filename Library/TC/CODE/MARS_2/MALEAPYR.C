/* maleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns an indicator for a leap year in the Martian calendar system.
   
   INPUTS:
   1. year, type int, the year, in the Martian calendar system. Valid
      values are positive integers, (> 0).
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the year is a
      leap year in the Martian calendar system, as follows:
      
      0, year IS NOT a leap year in the Martian calendar system
      1, year IS     a leap year in the Martian calendar system
   
   NOTES:
   1. Leap year within the Martian calendar is determined by two rules:
   
      1.1. Years are divided into groups of ten years, called
      a 'Martian decade', or 'mard'. Within a mard, odd-numbered
      years and the tenth year are leap years, consisting of 669 days.
      Years 2, 4, 6 and 8 are common years, consisting of 668 days. 
      
      1.2. Years evenly divisible by 2000 are common years. Hence, the
      tenth year of every 200th mard is common, not leap.
      
   2. This routine returns '0' for years less than 1. No other 
      validation is performed, and no warning is issued in this case.
      
*/

int martian_leap_year (int year)
{
   int x;

   if (year < 1)
      return (0);

   if ((year % 2000) == 0)     /* every 2000th year is common */
      return (0);

   x = year % 10;

   if (x == 0)
      return (1);              /* tenth year is leap year */
   else
      {
      if ((x % 2) == 1)        /* odd years are leap years */
         return (1);
      else
         return (0);           /* other even years are common */
      }
      
}

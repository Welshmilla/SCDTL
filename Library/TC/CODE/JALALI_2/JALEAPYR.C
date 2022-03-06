/* jaleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine identifies leap years in the Jalali calendar. Returns a '1'
   if the Jalali calendar year is a leap year, and '0' if the year is
   a common year.
   
   INPUTS:
   1. year, type int, a year in the Jalali calendar. Valid years are
      1 through INT_MAX (32767).
         
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the input 
      year is a leap year in the Jalali calendar:
      
      '0' the input year IS NOT a leap year
      '1' the input year IS     a leap year.
      
   NOTES:
   1. The table implements the rule for the distribution of leap years.
      The entry for index 0 is the entry for year 33, since 33 mod 33 = 0,
      causing the remainder of the table to read 'straight' (i.e., index
      'n' corresponds to year 'n' for 1 <= n <= 32).
      
   2. Routine returns '0' for years before 1, which are invalid years
      in the Jalali calendar. No other validation is performed, and no
      warning is issued in this case.   
*/

int jalali_leap_year (int year)
{
   int tab1 [33] = {0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 
                    1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0};
                    
   if (year < 1)
      return (0);
   else
      return (tab1 [year % 33]);                    
}

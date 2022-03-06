/* cpleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine for the Egyptian Coptic calendar system, which
   identifies Coptic leap years.
   
   INPUTS:
   1. year, type int, a year in the Egyptian Coptic calendar system.
   
   OUPUTS:
   1. Returned by routine, type int, an indicator whether the input 
      year is a leap year by the Egyptian Coptic calendar rule.
      
      Values returned are:
      
      0 = year IS NOT a leap year by the Egyptian Coptic calendar rule.
      1 = year IS     a leap year by the Egyptian Coptic calendar rule.
      
   NOTES:
   1. The routine intercepts negative values of 'year', since these are
      invalid in the Egyptian Coptic calendar system, and returns zero 
      for these years. No warning is issued in this case, and no other
      validation is performed.    
*/

int coptic_leap_year (int year)
{
   if (year < 0)
      return (0);

   if ( (year % 4) == 3)
      return (1);
   else
      return (0);   
}

/* inleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Determines whether a given year is a leap year, in the Indian civil 
   calendar system.

   INPUTS:
   1. saka_year, type int, integer representing a complete year in the 
      Saka Era. That is, the year is assumed to be a year in the reformed 
      Indian calendar, which set the date of 'Saka Era 1879 Caitra 1' 
      equivalent to the Western calendar date of 'A.D. 1957 March 22'.
      Valid values are 'saka_year' > 0.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the year is 
      a leap year by the rules of the Indian civil calendar, as follows:
   
      0 = input year IS NOT an Indian leap year.
      1 = input year IS     an Indian leap year.
      
   NOTES:
   1. The input year is assumed to be a 'complete' year, not a 2-digit
      abbreviation.
      
   2. The leap year correction described is a feature of the Indian civil
      calendar. Therefore, use of this routine is only valid with dates 
      in the Indian civil calendar system. The leap year corrections used
      in the Western calendar system are described by the routines
      'gregorian_leap_year ()' for Gregorian, and 'julian_leap_year ()' 
      for Julian dates.
      
   3. This function is used as a utility for other functions.
   
   4. In the Indian civil calendar, leap years follow the Gregorian 
      calendar method. Calculation of a leap year is accomplished by 
      first adding '78' to the year, to convert the Saka Era year to 
      its equivalent Western year number, then applying the rules of 
      the Gregorian calendar for leap year. 
      
   5. Years before Saka Era 1 are invalid in the Indian civil calendar. 
      This routine intercepts values less than '1', and sets them to '1',
      as the smallest valid value. No warning is issued in this case, 
      and no other validation is performed.
*/

int indian_leap_year (int saka_year)
{
   int y;

   y = saka_year;
   
   if (y < 1)
      y = 1;

   y += 78;
      
   if ( (y % 4 == 0) && (y % 100 != 0) || (y % 400 == 0) )
      return (1);
   else
      return (0);
}

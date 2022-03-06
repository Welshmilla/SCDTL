/* isleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Determines whether a given year is a leap year, in the Islamic calendar
   system.

   INPUTS:
   1. year, integer representing a complete year in the Era of the Hijra.
      That is, the year is a year 'Anno Hegirae', in which A.H. 1 
      corresponds to the year A.D. 622 in the Western calendar.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the year is 
      a leap year in the Islamic calendar, as follows:
   
      0 = input year IS NOT an Islamic leap year.
      1 = input year IS     an Islamic leap year.
      
   NOTES:
   1. The input year is assumed to be a 'complete' year, not a 2-digit
      abbreviation.
      
   2. The leap year correction described is a feature of the Islamic 
      calendar. Therefore, use of this routine is only valid with dates 
      in the Islamic calendar system. The leap year corrections used
      in the Western calendar system are described by the routines
      'gregorian_leap_year ()' for Gregorian, and 'julian_leap_year ()' 
      for Julian dates.
      
   3. This function is used as a utility for other functions.
   
   4. In the Islamic tabular calendar, years occur in a thirty-year cycle.
      Years 2, 5, 7, 10, 13, 16, 18, 21, 24, 26 and 29 of the cycle are
      designated as leap years (11 of the 30). In a leap year, one extra
      day is added to the 12th month, Dhu al-Hijjah.
      
   5. In this routine, the year is used modulo-30. This results in the
      30th year of the cycle being assigned an index of 0, so the table
      is 'wrapped', to start with year 30 of the cycle.
      
   6. Years before A.H. 1 are invalid in the Islamic calendar. Therefore,
      the routine intercepts such dates, and converts any year before 1
      to 1. No warning is issued in this case.
*/

int islamic_leap_year (int year)
{
   int index;
   int tab [30] = {0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 
                   1, 0, 0, 1, 0, 0, 1, 0, 1, 0,
                   0, 1, 0, 0, 1, 0, 1, 0, 0, 1};

   index = year;
   
   if (index < 1)
      index = 1;
      
   index = (index % 30);
       
   return (tab [index]);
}

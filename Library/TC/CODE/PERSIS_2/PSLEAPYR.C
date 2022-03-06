/* psleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine returns a '1' if the input year is a leap year in the
   Persian Solar calendar, and a '0' if the year is a common year.

   The leap year rule for this calendar was supplied by Mr. Hamed 
   Eshraghian.

   INPUTS:
   1. year, type int, the year for which the leap year status is desired.
      Valid values are 1 through 32767.
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator of the leap year
      status of the input 'year', as follows:
      
      Indicator  Meaning
      ---------  -------
      
          0      Year IS NOT a leap year in the Persian Solar calendar.
          1      Year IS     a leap year in the Persian Solar calendar.
          
   NOTES:
   1. No validation is performed on the input 'year'.
   
   2. The leap year rule for the Persian Solar calendar is relatively
      complex, compared to formal leap year rules in other calendars.
      This complexity prevents a simple calculation rule for Julian Day
      numbers.
      
   3. A year which is not a leap year is, by definition, a common year.   
*/

int persis_leap_year (int year)
{
   long yl, rl;
   
   yl = (long) year;
   rl = (((yl + 38L) * 31L) % 128L);
   
   if (rl < 31L)
      return (1);
   else
      return (0);
}

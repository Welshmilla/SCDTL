/* frdda2da.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of the day of the month in the French Revolutionary 
   calendar (FRC), given the number of the Decade and day of the Decade
   in that calendar.
   
   Information is taken from 'French Revolutionary Calendar', New York
   Zoetrope, 1982, ISBN 0-918432-43-X.
   
   INPUTS:
   1. decade, type int, representing the number of the Decade in the FRC.
      Valid values are 1 through 3.
      
   2. day, type int, representing the day in the Decade. Valid values are
      1 through 10.
   
   OUTPUTS:
   1. Returned by routine, type int, the number of the day in the month. 
      Valid values are 1 through 30.
      
   NOTES:
   1. Each regular month in the FRC has 30 days. These 30 days are 
      distributed in 3 Decades, each of 10 days. Therefore, the following
      table gives the day of the month for each combination of Decade
      and day of Decade:
      
                          Day of Decade
                  -----------------------------
      Decade       1  2  3  4  5  6  7  8  9 10
      ------      -- -- -- -- -- -- -- -- -- -- 
        1          1  2  3  4  5  6  7  8  9 10
        2         11 12 13 14 15 16 17 18 19 20
        3         21 22 23 24 25 26 27 28 29 30
      
   2. This routine validates the inputs, returning zero if either input
      falls outside its valid range.
   
   3. The 'Decade' is the general equivalent of a 'week' unit. Each month
      of the FRC was divided into 3 'Decades' of 10 days, much like the
      'decans' of the Egyptian calendar. The tenth day of the decade was
      considered a day of rest.
*/

int frc_decade_and_day_to_day (int decade, int day)
{
   if ((decade < 1) || (decade > 3))
      return (0);
      
   if ((day < 1) || (day > 10))
      return (0);
      
   return (((decade - 1) * 10) + day);      
}

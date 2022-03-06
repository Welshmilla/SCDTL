/* frda2dda.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of the day within a 'Decade' of the French
   Revolutionary calendar (FRC), given the day of the month in that
   calendar.
   
   Information is taken from 'French Revolutionary Calendar', New York
   Zoetrope, 1982, ISBN 0-918432-43-X.
   
   INPUTS:
   1. day, type int, representing the day in the month. Valid values are
      1 through 30.
   
   OUTPUTS:
   1. Returned by routine, type int, the day within the Decade. Valid
      values are 1 through 10.
      
   NOTES:
   1. Each regular month in the FRC has 30 days. These 30 days are 
      distributed in 3 Decades, each of 10 days. Therefore, the following
      relationship exists between days of the month and days of a Decade:
      
      Day number in a month    Day number in a Decade
      ---------------------    ----------------------
      1, 11, 21                 1 
      2, 12, 22                 2
      3, 13, 23                 3
      4, 14, 24                 4
      5, 15, 25                 5
      6, 16, 26                 6
      7, 17, 27                 7
      8, 18, 28                 8
      9, 19, 29                 9
     10, 20, 30                10 
   
   2. This routine does not validate the input, since validation of 'day'
      may be performed by the 'valid_date_frc ()' routine, prior to a call
      to this function.
   
   3. The 'Decade' is the general equivalent of a 'week' unit. Each month
      of the FRC was divided into 3 'Decades' of 10 days, much like the
      'decans' of the Egyptian calendar. The tenth day of the decade was
      considered a day of rest.
*/

int frc_day_to_decade_day (int day)
{
   int d;
   
   d = day % 10;
   
   if (d == 0)
      d = 10;
      
   return (d);
}

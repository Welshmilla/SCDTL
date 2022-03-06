/* frda2dnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of the 'Decade' in the French Revolutionary calendar 
   (FRC), given the day of the month in that calendar.
   
   Information is taken from 'French Revolutionary Calendar', New York
   Zoetrope, 1982, ISBN 0-918432-43-X.
   
   INPUTS:
   1. day, type int, representing the day in the month. Valid values are
      1 through 30.
   
   OUTPUTS:
   1. Returned by routine, type int, the number of the Decade. Valid
      values are 1 through 3.
      
   NOTES:
   1. Each regular month in the FRC has 30 days. These 30 days are 
      distributed in 3 Decades, each of 10 days. Therefore, the following
      relationship exists between days of the month and days of a Decade:
      
      Day number in a month    Decade number
      ---------------------    ----------------------
       1 through 10             1 
      11 through 20             2
      21 through 30             3
   
   2. This routine does not validate the input, since validation of 'day'
      may be performed by the 'valid_date_frc ()' routine, prior to a call
      to this function.
   
   3. The 'Decade' is the general equivalent of a 'week' unit. Each month
      of the FRC was divided into 3 'Decades' of 10 days, much like the
      'decans' of the Egyptian calendar. The tenth day of the decade was
      considered a day of rest.
*/

int frc_day_to_decade_number (int day)
{
   return (((day - 1) / 10) + 1);
}

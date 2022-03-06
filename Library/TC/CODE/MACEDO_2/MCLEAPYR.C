/* mcleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine determines whether a year is a leap year in the
   Macedonian calendar system.
   
   INPUTS:
   1. year, type int, the year to be examined.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the year
      is a leap year in the Macedonian calendar system:
      
      0 = year IS NOT a leap year in the Macedonian calendar system
      1 = year IS     a leap year in the Macedonian calendar system
   
   NOTES:
   1. This routine does not validate the inputs. 

   2. This routine assumes the Macedonian calendar. Leap years are those
      which are evenly divisible by 4, following the 'Julian' rule.
*/

int macedonian_leap_year (int year)
{
   if ((year % 4) == 0)
      return (1);
   else
      return (0);
}

/* jwleapyr.c 

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to identify a year in the Jewish calendar system 
   as a leap year, or not. In a given 19-year cycle, years 3, 6, 8, 
   11, 14, 17 and 19 are leap years. The rest are common years.
   
   INPUTS:
   1. am, the year in the Jewish calendar system, given as 'Anno Mundi'.
      Valid values are 'am' > 0.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the input year
      is a leap year in the Jewish calendar system. Values are:
      
      0 = the year IS NOT a leap year (and therefore is a common year).
      1 = the year IS     a leap year (and therefore NOT a common year).
      
   NOTES:
   1. This routine uses the year, modulo 19, to generate an index from 
      0 to 18 for a look-up table. Note that the table is 'wrapped', so 
      that year 19 appears as index 0.
   
   2. This routine intercepts negative year numbers and uses the 
      absolute value. No warning is issued in this case.
      
   3. This routine intercepts the value of '0' for 'am', and sets it
      to '1', as the smallest valid value. No warning is issued in this
      case, and no other validation is performed.
*/   

int jewish_leap_year (int am)
{
   int index;
   int tab [19] = {1, 0, 0, 1, 0, 0, 1, 0, 1, 0, 
                   0, 1, 0, 0, 1, 0, 0, 1, 0};
             
   index = am;
   
   if (index < 0)
      index = -index;

   if (index == 0)
      index = 1;
                           
   return (tab [(index % 19)]);
}

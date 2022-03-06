/* psdainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a month in the Persian Solar calendar.

   INPUTS:
   1. year, type int, the year in the Persian Solar calendar for which 
      the number of days in a month is required.
      
   2. month, type int, the month in 'year' for which the number of days
     is required.
    
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the year and 
      month input.
   
   NOTES:
   1. The names and lengths of the months, supplied by Mr. Hamed 
      Eshraghian, are as follows:
     
     Month   Name      Days in month
     ----- ----------- -------------
       1   Farvardin      31
       2   Ordibehesht    31
       3   Khordad        31
       4   Teer           31
       5   Mordad         31
       6   Shahrivar      31
       7   Mehr           30
       8   Aban           30
       9   Azar           30
      10   Dey            30
      11   Bahman         30
      12   Esfand         29 (30 in leap years)
      
   2. The routine returns a value of '0' for the following invalid 
      inputs:
      
      2.1. The 'year' is less than '1'.
      2.2. The 'month' is not in the range 1 through 12.
      
      No other validation is performed and no warning is issued in these
      cases.
*/

#include "persis_2.h"

int persis_days_in_month (int year, int month)
{
   int tab [12] = {31, 31, 31, 31, 31, 31, 30, 30, 30, 30, 30, 29};
   
   if (year < 1)
      return (0);
      
   if ((month < 1) || (month > 12))
      return (0);
      
   if (month == 12)
      {
      if (persis_leap_year (year))
         tab [11]++;
      }
 
   return (tab [month - 1]);            
}

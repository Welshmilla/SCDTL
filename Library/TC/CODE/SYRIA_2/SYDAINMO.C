/* sydainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month of the Syrian calendar.

   INPUTS:
   1. year, type int, a positive integer representing a year in the Syrian
      calendar system.
   2. month, type int, in the range 1 through 12, representing the month
      in the Syrian calendar system.
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 12, or year
      values less than 1. No other validation is performed, and no warning
      is issued in these cases.

   2. Returns '28' for the fifth month in common years, and '29' for the 
      fifth month in leap years, which occur every four years.
      
   3. The index is the actual normal month number, 1 - 12, so the month
      number can be used 'straight'.
*/

#include "syria_2.h"

int syrian_days_in_month (int year, int month)
{
   int d;
   int tab [12] = {31, 30, 31, 31, 28, 31, 30, 31, 30, 31, 31, 30};

   if (year < 1)
      return (0);
   
   if ( (month < 1) || (month > 12) )
      return (0);

   d = tab [month - 1];   

   if (month == 5)
      {
      if (syrian_leap_year (year))
         d++;
      }
      
   return (d);       
}

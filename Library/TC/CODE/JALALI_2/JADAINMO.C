/* jadainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the number of days in a month, for a given year and
   month, in the Jalali calendar. 
   
   INPUTS:
   1. year, type int, the year in the Jalali calendar. Valid values 
      are 1 through INT_MAX (32767).
      
   2. month, type int, the month in the Jalali calendar. Valid values
     are 1 through 12.
     
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the given
      year and month. The year is used only to determine the number
      of days in the twelfth month, which contains 29 days in common 
      years and 30 days in leap years. Months 1 through 6 contain 31
      days, and months 7 through 11 contain 30 days.
      
   NOTES:
   1. Routine returns '0' for invalid year (less than 1) or month
      (not in range 1 - 12). No other validation is performed, and
      no warning is issued in this case.
*/

#include "jalali_2.h"

int jalali_days_in_month (int year, int month)
{
   int tab1 [12] = {31, 31, 31, 31, 31, 31, 30, 30, 30, 30, 30, 29};
   
   if (year < 1)
      return (0);
      
   if ((month < 1) || (month > 12))
      return (0);
      
   if (jalali_leap_year (year))
      tab1 [11]++;
      
   return (tab1 [month - 1]);   
}

/* mcdainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month of the Macedonian 
   calendar.

   INPUTS:
   1. month_index, integer in the range 1 to 12, representing the month.
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 12.

   2. Returns '28' for the sixth month in common years, and '29' for the 
      sixth month in leap years, which occur every four years.
      
   3. The index is the actual normal month number, 1 - 12, so the month
      number can be used 'straight'.
*/

#include "macedo_2.h"

int macedonian_days_in_month (int year, int month)
{
   int d;
   int tab [12] = {30, 31, 30, 31, 31, 28, 31, 30, 31, 30, 31, 31};
   
   if ( (month < 1) || (month > 12) )
      return (0);

   d = tab [month - 1];   

   if (month == 6)
      {
      if (macedonian_leap_year (year))
         d++;
      }
      
   return (d);       
}

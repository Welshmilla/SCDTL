/* aldainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month of the Alexandrian calendar.

   INPUTS:
   1. year, type int, the year in the Alexandrian calendar system. Valid
      years are positive integers (> 0).
   
   1. month, type int, in the range 1 to 13, representing the month,
      as follows:
      
       1 = First month of 30 days.
       2 = Second month of 30 days.
           etc.
       12 = Twelfth month of 30 days.
       13 = Epagomenal period ('month') of 5 days, or 6 days in leap years.
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 13.

   2. Returns '5' or '6' for the thirteenth month. The Alexandrian calendar 
      consists of 12 months of 30 days, and an epagomenal period of 5 days, 
      or 6 days in leap years, to make a total of 365 days. 
      
   3. The index is the actual normal month number, 1 - 13, so the month
      number can be used 'straight'.
*/

#include "alexan_2.h"

int alexandrian_days_in_month (int year, int month)
{
   if ( (month < 1) || (month > 13) )
      return (0);

   if ( (month > 0) && (month < 13))
       return (30);
       
   if (month == 13)
      {
      if (alexandrian_leap_year (year))
         return (6);
      else
         return (5);   
      }
      
   return (0);       
}

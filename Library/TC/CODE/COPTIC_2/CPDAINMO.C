/* cpdainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month, for a given year, of 
   the Egyptian Coptic calendar.

   INPUTS:
   1. month_index, integer in the range 1 to 13, representing the month,
      as follows:
      
       1 = First month of 30 days.
       2 = Second month of 30 days.
           etc.
       12 = Twelfth month of 30 days.
       13 = Epagomenal period ('month') of 5 days (6 days in leap years).

   2. year, type int, the year in the Coptic calendar.
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 13.
   
   2. Returns '0' for year values less than zero.

   3. Returns '5' or '6' for the thirteenth month. The Egyptian Coptic 
      calendar consists of 12 months of 30 days, and an epagomenal 
      period of 5 days, to make a total of 365 days. The intercalary 
      day in the Coptic calendar is added at the end of the year in 
      Coptic leap years.
      
   4. The index is the actual normal month number, 1 - 13, so the month
      number can be used 'straight'.

*/

#include "coptic_2.h"

int coptic_days_in_month (int month_index, int year)
{
   if (year < 0)
      return (0);

   if ( (month_index < 1) || (month_index > 13) )
      return (0);

   if ( (month_index > 0) && (month_index < 13))
      return (30);
       
   if (month_index == 13)
      {
      if (coptic_leap_year (year) )
         return (6);
      else
         return (5);   
      }
      
   return (0);       
}

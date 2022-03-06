/* madainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Returns the number of days in a given month of the Martian calendar.

   INPUTS:
   1. year, type int, the year in the Martian calendar system. Valid
      years are positive integers (> 0).
   
   1. month, type int, in the range 1 to 12, representing the month,
      as follows:
      
      Month: 1  2  3  4  5  6  7  8  9 10 11 12
      Days: 56 56 55 56 56 55 56 56 55 56 56 55 in common years
                                             56 in leap years

   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 12.

   2. Returns '55' or '56' for the twelfth month. 
      
   3. The index is the actual normal month number, 1 - 12, so the month
      number can be used 'straight'.
*/

#include "mars_2.h"

int martian_days_in_month (int year, int month)
{
   if (year < 1)
      return (0);

   if ((month < 1) || (month > 12))
      return (0);

   if ((month == 3) || (month == 6) || (month == 9))
       return (55);
       
   if (month == 12)
      {
      if (martian_leap_year (year))
         return (56);
      else
         return (55);
      }

   return (56);
}

/* badainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month of the Baha'i faith 
   calendar.

   INPUTS:
   1. month, type int, in the range 1 to 20, representing the month,
      as follows:
      
       1 = First month of 19 days.
       2 = Second month of 19 days.
           etc.
       18 = Eighteenth month of 19 days.
       19 = Intercalary period ('month') of 4 days (5 days in leap years).
       20 = Nineteenth month of 19 days.
      
   2. year, type int, representing the year. The valid range is the
      range of type int.
          
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 20.

   2. Returns '4' or '5' for the intercalary period. The Baha'i calendar
      consists of 19 months of 19 days, and an intercalary period of 4 
      or 5 days, called 'Ayyam-i-Ha', inserted between the eighteenth and
      nineteenth months.
      
   3. The index is the actual normal month number for months 1 - 18. The
      intercalary period is assigned index 19, so the nineteenth month
      is assigned index 20. This convention MUST be observed in calling
      this routine.
*/

#include "bahai_2.h"

int bahai_days_in_month (int year, int month)
{
   if ( (month < 1) || (month > 20) )
      return (0);

   if ( (month > 0) && (month < 19))
      return (19);
       
   if (month == 19)
      {
      if (bahai_leap_year (year))
         return (5);
      else
         return (4);
      }
      
   if (month == 20)
      return (19);
           
   return (0);       
}

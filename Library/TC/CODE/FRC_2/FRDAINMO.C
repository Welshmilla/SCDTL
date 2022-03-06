/* frdainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month of the French Revolutionary 
   calendar.

   INPUTS:
   1. month, type int, in the range 1 to 13, representing the month,
      as follows:
      
       1 = First month of 30 days.
       2 = Second month of 30 days.
           etc.
       12 = Twelfth month of 30 days.
       13 = Epagomenal period ('month') of 5 days (6 days in leap years).
      
   2. year, type int, representing the year. The valid historical range
      is 1 to 14, but the FRC leap year routine is proleptic, so the actual
      valid range for this input is the range of type int.
          
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month and year.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 13. The
      routine does not validate the 'year' input. Use the routine
      'valid_date_frc ()' to validate FRC dates prior to calling this 
      routine.

   2. Returns '30' for months 1 through 12. For month 13, returns '5'
      if 'year' is an FRC common year, or '6' if 'year' is an FRC leap 
      year. The FRC consists of 12 months of 30 days, and an epagomenal 
      period of 5 or 6 days, called the 'Sansculottides', which was not 
      considered to be a month, but rather consisted of 5 or 6 named 
      intercalary days, inserted at the end of the FRC year. These days 
      were intended to make the FRC a perpetual calendar.
      
   3. The index is the actual normal month number, 1 - 13, so the month
      number can be used 'straight'.
*/

#include "frc_2.h"

int frc_days_in_month (int month, int year)
{
   if ( (month < 1) || (month > 13) )
      return (0);

   if ( (month > 0) && (month < 13))
       return (30);
       
   if (month == 13)
      {
      if (frc_leap_year (year))
         return (6);
      else
         return (5);
      }
      
   return (0);       
}

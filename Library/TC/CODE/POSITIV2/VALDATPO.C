/* valdatpo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns an indicator whether a given date is valid within
   the Positivist calendar.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure containing the date to be
      validated. Valid values are:
      1.1. month : 1 through 14 in common years, 
                   1 through 15 in leap years.
      1.2. day   : 1 through 28 in months 1 - 13.
                   1 in month 14
                   1 in month 15
      1.3. year  : 1583 through INT_MAX (32767). Year values are 
         restricted to the Gregorian calendar in the SCDTL realization
         of this calendar.      
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the input is
      a valid date, by the rules of the Positivist calendar. Values are:
      
      0 = date is NOT valid.
      1 = date IS     valid.
      
   NOTES:
   1. The convention is used that the 'Complementary' (365th) day is
      day 1 in month 14. This day belongs to no month and has no DOW
      in the calendar proper, by definition. 
      
   2. The convention is used that the 'Leap' (366th) day is day 1 in
      month 15. This day belongs to no month and has no DOW in the
      calendar proper, by definition.     
*/

#include "positiv2.h"

int valid_date_positivist (struct DATE_INFO *date)
{
   int y, m, d;
   
   y = date->year;
   m = date->month;
   d = date->day;
   
   if (y < 1583)
      {
      if (y == 1582)
         {
         if (m < 10)
            return (0);
         else
            {
            if (m == 10)
               {
               if (d < 26)
                  return (0);
               }
            }   
         }
      else
         return (0);
      }
      
   if (m < 1)
      return (0);
      
   if (m > 15)
      return (0);
      
   if (d < 1)
      return (0);
      
   if (d > positivist_days_in_month (m))
      return (0);

   if (!positivist_leap_year (y))
      {
      if (m > 14)
         return (0);
      }
      
   return (1);               
}

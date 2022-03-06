/* valdatba.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the Baha'i
   faith calendar system.

   INPUTS:
   1. d, pointer to a DATE_INFO structure, containing the date to 
      be validated. Valid values are:
      
      1.1. year, range 1 through 30924.
      1.2. month, range 1 through 20.
      1.3. day, range 1 through 19, months 1 - 18 and 20.
                range 1 through 4, month 19, common years
                range 1 through 5, month 19, leap years.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the date
      is valid according to the rules of the Baha'i system:
      
      0 = input date IS NOT valid in Baha'i system.
      1 = input date IS     valid in Baha'i system.
      
   NOTES:
   1. This routine checks for dates prior to the beginning of the epoch
      01 Baha 1 B.E. (year = 1, month = 1 and day = 1). This is the day 
      of the vernal equinox, 21 March 1844. 
      
   2. This routine CANNOT be used to check proleptic Baha'i dates for 
      validity, since it returns '0' for dates prior to the epoch.
      
   3. This routine assumes the use of month index 19 for the intercalary 
      period, and month index 20 for the nineteenth month. This convention
      MUST be observed for this routine.
      
   4. The largest date in the Gregorian calendar which can be represented
      in the SCDTL system is 32767/12/31 (YMD). This date is the equivalent
      of the date 30924/16/1 in the Baha'i calendar. Therefore, it is 
      possible to construct Baha'i dates which cannot be represented in 
      the Gregorian calendar. This routine rejects any date after the
      Baha'i date of 30924/16/1 as invalid. This is done only because the 
      Baha'i calendar is specifically slaved to the Gregorian calendar.
*/

#include "bahai_2.h"

int valid_date_bahai (struct DATE_INFO *d)
{
   int year, month, day, last_day;

   year = d->year;
   month = d->month;
   day = d->day;

   if ((year < 1) || (year > 30924))
      return (0);
      
   if ( (month < 1) || (month > 20) )
      return (0);
      
   if ( (day < 1) || (day > 19) )
      return (0);   
         
   if (month == 19)
      {
      if (bahai_leap_year (year) )
         last_day = 5;
      else
         last_day = 4;
      }
   else
      last_day = 19;   

   if (day > last_day)
      return (0);

/* Maximum date check for conversion to Gregorian calendar. */

   if (year == 30924)
      {
      if (month > 16)
         return (0);
      else
         {
         if (month == 16)
            {
            if (day > 1)
               return (0);
            }
         }   
      }
      
   return (1);   
}

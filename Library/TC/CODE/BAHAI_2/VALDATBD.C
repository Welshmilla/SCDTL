/* valdatbd.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine validates a date in the Badi calendar, which is the
   immediate predecessor of the Baha'i calendar. This routine performs
   a complete validation, including a check for largest permissible date.
   
   INPUTS:
   1. badi, pointer to a BADI_DATE structure containing the Badi calendar
      date to be validated. Valid values are:
      
      1.1. kull_i_shay : 1 through 86.
      1.2. vahid       : 1 through 19.
      1.3. year        : 1 through 19.
      1.4. month       : 1 through 20.
      1.5. day         : 1 through 19, for months 1 - 18 and 20.
                         1 through 4, month 19, common year.
                         1 through 5, month 19, leap year.
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the date
      is valid according to the rules of the Badi system:
      
      0 = input date IS NOT valid in Badi system.
      1 = input date IS     valid in Badi system.
      
   NOTES:
   1. This routine checks for dates prior to the beginning of the epoch
      (kull_i_shay = 1, vahid = 1, year = 1, month = 1 and day = 1). 
      This is the day of the vernal equinox, 21 March 1844 A.D. 
      
   2. This routine CANNOT be used to check proleptic Badi dates for 
      validity, since it returns '0' for dates prior to the epoch.
      
   3. This routine assumes the use of month index 19 for the intercalary 
      period, and month index 20 for the nineteenth month. This convention
      MUST be observed for this routine.
      
   4. The largest date in the Gregorian calendar which can be represented
      in the SCDTL system is 32767/12/31 (YMD). This date is the equivalent
      of the date 30924/16/1 in the Baha'i calendar. This date is the 
      equivalent of 86/13/11/16/1 in the Badi calendar, which is the largest 
      date which can be represented successfully in the Badi calendar.
*/

#include "bahai_2.h"

int valid_date_badi (struct BADI_DATE *badi)
{
   int k, v, y, m, d;
   struct DATE_INFO bahai;

/* Check against largest permissible Badi date. */
   
   if (!valid_date_badi_max (badi))
      return (0);
      
   k = badi->kull_i_shay;
   v = badi->vahid;
   y = badi->year;
   m = badi->month;
   d = badi->day;

/* General quick value checks for gross errors in units. */
      
   if (k < 1)
      return (0);
      
   if ((v < 1) || (v > 19))
      return (0);
      
   if ((y < 1) || (y > 19))
      return (0);
 
   if ((m < 1) || (m > 20))
      return (0);

   if ((d < 1) || (d > 19))
      return (0);
 
/* 
   Specific checks for month and relations in both calendars, including
   number of intercalary days in common and leap years. At this point,
   the kull_i_shay, vahid and year variables have been validated, so they
   can be used to form an equivalent Baha'i year. The validation can then
   proceed by using the Baha'i validation routine.
*/   

   bahai = badi_date_to_bahai_date (badi);
   
   if (!valid_date_bahai (&bahai))
      return (0);
      
   return (1);      
}

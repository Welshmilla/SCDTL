/* valdatfr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the French
   Revolutionary calendar (FRC) system.

   INPUTS:
   1. d, pointer to a DATE_INFO structure, containing the date to 
      be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the date
      is valid according to the rules of the FRC system:
      
      0 = input date IS NOT valid in FRC system.
      1 = input date IS     valid in FRC system.
      
   NOTES:
   1. This routine checks for dates prior to the beginning of the epoch
      01 Vendemiaire An I, (year = 1, month = 1 and day = 1). This is
      the day of the autumnal equinox, 22 September 1792. The FRC was 
      actually put into first use on the Gregorian date 06 OCT 1793 
      (15 Vendemiaire An II), JD# 2376219.
      
   2. The routine checks for dates after 31 December 1805, the last date
      for which the FRC was used in France, by virtue of an agreement
      between Napoleon I and Pope Pius VII to return to the use of the 
      Gregorian calendar. The date corresponding in the FRC is the date
      10 Nivose An XIV (14-4-10), or JD# 2380687. The calendar was revived 
      briefly during the period of the Paris Commune.
      
   3. This routine CANNOT be used to check proleptic FRC dates for validity, 
      since it returns '0' for dates outside the historical date range of 
      use.
*/

#include "dateinfo.h"
#include "frc_2.h"

int valid_date_frc (struct DATE_INFO *d)
{
   int year, month, day, last_day;

   year = d->year;
   month = d->month;
   day = d->day;

   if ( (year < 1) || (year > 14) )
      return (0);
      
   if ( (month < 1) || (month > 13) )
      return (0);
      
   if ( (day < 1) || (day > 30) )
      return (0);   

/* 
   The following code checks for dates past 31 December 1805. 
   The corresponding FRC date is year = 14, month = 4, day = 10.
   The JD# for this date is 2380687.
*/

   if ( (year == 14) && (month > 4) )
      return (0);
      
   if ( (year == 14) && (month == 4) && (day > 10) )
      return (0);
         
   if (month == 13)
      {
      if (frc_leap_year (year) )
         last_day = 6;
      else
         last_day = 5;
      }
   else
      last_day = 30;   

   if (day > last_day)
      return (0);
   else
      return (1);   
}

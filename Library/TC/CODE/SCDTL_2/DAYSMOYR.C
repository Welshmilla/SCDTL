/* daysmoyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month for a given year for the
   Western (Julian and Gregorian) calendar.

   INPUTS:
   1. year, type int, the year. Valid years are integers. Years are
      assumed to follow the 'astronomical' convention, so year '0'
      represents year '1 B.C.' in common usage, and year '- N' represents
      year 'N + 1 B.C.', in general.
      
   2. month, type int, integer in the range 1 to 12, representing the 
      month, as follows:
      
      1  = January 
      2  = February
      ...
      
      12 = December
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month and year.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 12.

   2. Returns '28' or '29' for February. No separate leap year check is
      required. This routine is therefore different from the related
      routine in this series, 'days_in_month ()', which ignores year.
      
   3. Returns '21' for October 1582. This month and year are a special
      case in the Western calendar, containing the boundary between the
      Julian and Gregorian calendars. The date of 04 OCT 1582 is followed
      immediately by 15 OCT 1582, causing this one month to contain only
      21 days.
      
   4. The index is the actual normal month number, 1 - 12. The correction
      to begin indexing at zero occurs inside the routine, so the month
      number can be used 'straight'.
*/

#include "scdtl_2.h"

int days_in_month_for_year (int year, int month)
{
   int days;

   days = days_in_month (month);

   if (month == 2)
      {
      if (year < 1583)
         {
         if (julian_leap_year (year))
            days++;
         }
      else
         {
         if (gregorian_leap_year (year))
            days++;
         }   
      }
   else
      {
      if (month == 10)
         {
         if (year == 1582)
            days = 21;
         }
      }   
      
   return (days);        
}

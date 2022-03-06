/* wcdt2dan.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the number of the day within the year for a date
   in The World Calendar (WC).
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure containing the WC
      date for which the day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type int, an integer representing the number
      of the day within the given year. The values are 1 through 365
      in common years, and 1 through 366 in leap years. The WC uses
      the Gregorian leap year rule.
      
   NOTES:
   1. This routine returns a value of '0' for invalid WC dates.
   
   2. This routine uses a table which contains the cumulative number of
      days at the beginning of each month. For leap years, the entries for
      months 7 through 12 are incremented to account for the intercalated
      'Day L'.
      
   3. This routine uses the convention that 'Day Y' is 31 December,
      and 'Day L' is June 31.
   
*/

#include "worldc_2.h"

int wc_date_to_day_number (struct DATE_INFO *date)
{
   int i, n, d, m, y;
   int tab [12] = {0, 31, 61, 91, 122, 152, 182, 213, 243, 273, 304, 334};
                   
   if (!valid_date_wc (date))
      return (0);
      
   y = date->year;
   m = date->month;
   d = date->day;
   
   if (wc_leap_year (y))
      {
      for (i = 6; i < 12; i++)
          tab [i]++;
      }
      
   n = tab [m - 1] + d;
   
   return (n);
}

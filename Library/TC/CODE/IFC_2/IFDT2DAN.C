/* ifdt2dan.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the number of the day within the year for a date
   in the International Fixed Calendar (IFC).
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure containing the IFC
      date for which the day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type int, an integer representing the number
      of the day within the given year. The values are 1 through 365
      in common years, and 1 through 366 in leap years. The IFC uses
      the Gregorian leap year rule.
      
   NOTES:
   1. This routine returns a value of '0' for invalid IFC dates.
   
   2. This routine uses a table which contains the cumulative number of
      days at the beginning of each month. For leap years, the entries for
      months 7 through 13 are incremented to account for the intercalated
      'Leap Day'.
      
   3. This routine uses the convention that 'Skip Day' is 29 December,
      and 'Leap Day' is June 29.
   
*/

#include "ifc_2.h"

int ifc_date_to_day_number (struct DATE_INFO *date)
{
   int i, n, d, m, y;
   int tab [13] = {0, 28, 56, 84, 112, 140, 168, 
                   196, 224, 252, 280, 308, 336};
                   
   if (!valid_date_ifc (date))
      return (0);
      
   y = date->year;
   m = date->month;
   d = date->day;
   
   if (ifc_leap_year (y))
      {
      for (i = 6; i < 13; i++)
          tab [i]++;
      }
      
   n = tab [m - 1] + d;
   
   return (n);
}

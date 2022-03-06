/* valdatmc.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the Macedonian 
   calendar system.

   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the Macedonian 
      date to be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, with the following values:
      
      0 = input date is INVALID in Macedonian calendar system.
      1 = input date is   VALID in Macedonian calendar system.
      
   NOTES:
   1. To validate dates in the Western calendar system, use the routine
      'valid_date_julian' for Julian dates and 'valid_date_gregorian'
      for Gregorian dates.
      
   2. The input date is a date in the Macedonian calendar system, 
      not a Western system.
      
   3. Valid years in the Macedonian calendar are positive integers (> 0).
      Valid months are 1 to 12. Valid days are as follows:
      
      Month  Valid day range
      -----  ---------------
      1       30
      2       31
      3       30
      4       31
      5       31
      6       28, 29 in leap years
      7       31
      8       30
      9       31
      10      30
      11      31
      12      31
*/

#include "macedo_2.h"

int valid_date_macedonian (struct DATE_INFO *date)
{
   int year, month, day, last;
   int tab [12] = {30, 31, 30, 31, 31, 28, 31, 30, 31, 30, 31, 31};

   year = date->year;
   month = date->month;
   day = date->day;

   if (year < 1)
      return (0);
      
   if ( (month > 12) || (month < 1) )
      return (0);
      
   if ( (day > 31) || (day < 1) )
      return (0);   

   last = tab [month - 1];
   
   if (month == 6)
      {
      if (macedonian_leap_year (year))
         last++;
      }   

   if (day > last)
      return (0);
   else
      return (1);   
}

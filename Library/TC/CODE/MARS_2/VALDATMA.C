/* valdatma.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the Martian 
   calendar system.

   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the Martian 
      date to be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, with the following values:
      
      0 = input date is INVALID in Martian calendar system.
      1 = input date is   VALID in Martian calendar system.
      
   NOTES:
   1. To validate dates in the Western calendar system, use the routine
      'valid_date_julian' for Julian dates and 'valid_date_gregorian'
      for Gregorian dates.
      
   2. The input date is a date in the Martian calendar system, not a 
      Western system.
      
   3. Valid years in the Martian are positive integers (> 0). Valid 
      months are 1 to 12. Valid days are 1 to 55 for months 3, 6 and
      9; and 56 for months 1, 2, 4, 5, 7, 8, 10 and 11. Valid days are 
      55 for month 12 in common years and 56 in leap years.
*/

#include "mars_2.h"

int valid_date_martian (struct DATE_INFO *date)
{
   int year, month, day;

   year = date->year;
   month = date->month;
   day = date->day;

   if (year < 1)
      return (0);
      
   if ((month > 12) || (month < 1))
      return (0);
      
   if ( (day > 56) || (day < 1) )
      return (0);   

   if ((month == 3) || (month == 6) || (month == 9))
      {
      if (day > 55)
         return (0);
      }

   if (month == 12)
      {
      if (martian_leap_year (year))
         {
         if (day > 56)
            return (0);
         }
      else
         {
         if (day > 55)
            return (0);
         }
      }

   return (1);   
}

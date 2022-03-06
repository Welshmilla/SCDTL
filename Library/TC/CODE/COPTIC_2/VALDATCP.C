/* valdatcp.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the Egyptian 
   Coptic calendar system.

   INPUTS:
   1. date, pointer to a DATE_INFO structure containing the Egyptian 
      Coptic date to be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, with the following values:
      
      0 = input date is INVALID in Egyptian Coptic calendar system.
      1 = input date is   VALID in Egyptian Coptic calendar system.
      
   NOTES:
   1. To validate dates in the Western calendar system, use the routine
      'valid_date_julian' for Julian dates and 'valid_date_gregorian'
      for Gregorian dates.
      
   2. The input date is a date in the Egyptian Coptic calendar system, 
      not a Western system.
      
   3. The first year of the Coptic calendar is year 0. There are 12
      months of 30 days, plus one epagomenal period of 5 days at the
      end of the year. Coptic leap years are those immediately preceding
      a year evenly divisible by 4. The intercalary day is added to the
      end of the year. The epagomenal period is here treated as a 
      thirteenth 'month' of 5 (or 6) days.
      
*/

#include "coptic_2.h"

int valid_date_coptic (struct DATE_INFO *date)
{
   int year, month, day;

   year = date->year;
   month = date->month;
   day = date->day;

   if (year < 0)
      return (0);
      
   if ( (month > 13) || (month < 1) )
      return (0);
      
   if ( (day > 30) || (day < 1) )
      return (0);   

   if (month == 13)
      {
      if (coptic_leap_year (year))
         {
         if (day > 6)
            return (0);
         }
      else
         {
         if (day > 5)
            return (0);
         }   
      }

   return (1);   
}

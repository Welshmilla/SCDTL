/* valdatal.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the Alexandrian 
   calendar system.

   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the Alexandrian 
      date to be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, with the following values:
      
      0 = input date is INVALID in Alexandrian calendar system.
      1 = input date is   VALID in Alexandrian calendar system.
      
   NOTES:
   1. To validate dates in the Western calendar system, use the routine
      'valid_date_julian' for Julian dates and 'valid_date_gregorian'
      for Gregorian dates.
      
   2. The input date is a date in the Alexandrian calendar system, 
      not a Western calendar system.
      
   3. Valid years in the Alexandrian are positive integers (> 0).
      Valid months are 1 to 13, with 13 representing the epagomenal period
      of 5 or 6 days. Valid days are 1 to 30 for months 1 to 12. Valid days
      for month 13 are 1 to 5 in common years, and 1 to 6 in leap years.
*/

#include "alexan_2.h"

int valid_date_alexandrian (struct DATE_INFO *date)
{
   int year, month, day;

   year = date->year;
   month = date->month;
   day = date->day;

   if (year < 1)
      return (0);
      
   if ( (month > 13) || (month < 1) )
      return (0);
      
   if ( (day > 30) || (day < 1) )
      return (0);   

   if (month == 13)
      {
      if (alexandrian_leap_year (year))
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

/* valdateg.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the ancient 
   Egyptian calendar system.

   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the ancient 
      Egyptian date to be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, with the following values:
      
      0 = input date is INVALID in ancient Egyptian calendar system.
      1 = input date is   VALID in ancient Egyptian calendar system.
      
   NOTES:
   1. To validate dates in the Western calendar system, use the routine
      'valid_date_julian' for Julian dates and 'valid_date_gregorian'
      for Gregorian dates.
      
   2. The input date is a date in the ancient Egyptian calendar system, 
      not a Western system.   
*/

#include "egypt_2.h"

int valid_date_egyptian (struct DATE_INFO *date)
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
      if (day > 5)
         return (0);
      }   

   return (1);   
}

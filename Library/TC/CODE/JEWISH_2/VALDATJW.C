/* valdatjw.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine validates a date in the Jewish calendar system.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      in the Jewish calendar system to be validated.
   
   OUPUTS:
   1. Returned by routine, type int, an indicator of the validity of
      the input date. Values are:
      
      0 = the input date IS NOT a valid date in the Jewish calendar system.
      1 = the input date IS     a valid date in the Jewish calendar system.
      
   NOTES:
   1. The date is assumed to be one in the traditional Jewish calendar 
      system, in which the year is a year 'Anno Mundi', valid > 0; the 
      month is numbered from 1 to 12 in a common year, and 1 to 13 in 
      a leap year; and the day is numbered from 1 to 29 or 30, depending 
      upon the month, and year.
*/

#include "jewish_2.h"

int valid_date_jewish (struct DATE_INFO *date)
{
   int y, m, d;

   y = date->year;
   m = date->month;
   d = date->day;
   
   if ( (y < 1) || (m < 1) || (d < 1) )
      return (0);
      
   if (jewish_leap_year (y))
      {
      if (m > 13)
         return (0);
      }      
   else
      {
      if (m > 12)
         return (0);
      }
 
   if (d > jewish_days_in_month (y, m))
      return (0);
      
   return (1);   
}

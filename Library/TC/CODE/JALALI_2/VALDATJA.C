/* valdatja.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine validates dates in the Jalali calendar. Returns a '1' for dates
   which are valid and '0' for dates which are not valid, by the rules of
   the Jalali calendar.

   INPUTS:
   1. date, a pointer to a DATE_INFO structure which contains the 
      date in the Jalali calendar to be validated.
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator of the validity of 
      the input date:
      
      '0': the input date IS     valid in the Jalali calendar
      '1': the input date IS NOT valid in the Jalali calendar
      
   NOTES:
   1. Leap year checks are performed by the 'jalali_days_in_month ()'
      routine, which calls the 'jalali_leap_year ()' routine.
*/

#include "jalali_2.h"

int valid_date_jalali (struct DATE_INFO *date)
{
   int y, m, d;
   
   y = date->year;
   m = date->month;
   d = date->day;
   
   if (y < 1)
      return (0);
      
   if ((m < 1) || (m > 12))
      return (0);

   if ((d < 1) || (d > 31))
      return (0);
      
   if (d > jalali_days_in_month (y, m))
      return (0);   
      
   return (1);   
}

/* jwdt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number for a given date in the Jewish
   calendar system.

   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date in the
      Jewish calendar system for which the Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number for the
      given date.
      
   NOTES:
   1. The input date is assumed to be a date in the Jewish calendar 
      system. The year is a year 'Anno Mundi', with valid values > 0.
      The month is valid for the range 1 to 12 for common years, and
      range 1 to 13 for leap years. The day is valid for the range 
      1 to 29 or 30, depending upon the month, and year.
      
   2. The input date is not validated. Use the routine in this series,
      'valid_date_jewish ()', to validate a Jewish calendar date.
      
   3. The output of this routine is completely compatible with the 
      Julian Day number system used throughout the SCDTL system, and 
      may be used directly for conversions to other calendar systems.   
*/

#include "jewish_2.h"

double jewish_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   int i, y, m, d;
   long day_count;
 
   y = date->year;
   m = date->month;
   d = date->day;
   
   day_count = rosh_hashanah (y);
   
   for (i = 1; i < m; i++)
       day_count += (long) (jewish_days_in_month (y, i));
       
   day_count += (long) (d - 1);
       
   jd = (double) (day_count);
   
   return (jd);
}

/* mcdt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number corresponding to a given
   date in the Macedonian calendar.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      for which the corresponding Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number for the
      input date.
      
   NOTES:

   1. Routine returns '0.0' for years less than 1 (i.e., dates prior 
      to the epoch of year 1, month 1, day 1, Macedonian). The routine 
      also '0.0' if the result of the conversion is prior to the epoch.

   2. The epoch is 01 SEP -311 (Julian), JD# 1607709.
   
   3. This routine assumes the Macedonian calendar, which consists 
      of 12 months with the following month lengths:
      
      {30, 31, 30, 31, 31, 28, 31, 30, 31, 30, 31, 31}
      
      The new year occurs on 1 September (Julian). An intercalary day is 
      inserted at the end of the sixth month in leap years.
*/

#include "macedo_2.h"

double macedonian_date_to_JD0 (struct DATE_INFO *date)
{
   int y, m;
   int tab [12] = {0, 30, 61, 91, 122, 153, 181, 212, 242, 273, 303, 334};
   double jd;
   long yp, mp, dp, jdl;
         
   y = date->year;
   
   if (y < 1)
      return (0.0);
      
   m = date->month;
   yp = 1607708L + (long) (y / 4) * 1461L;
   yp += (long) ( (y % 4) - 1) * 365L;
   
/* Correction for 366 days in fourth year. */
   
   if ((y % 4) == 0)
      yp--;
      
   mp = (long) (tab [m - 1]);
   
   if (m > 6)
      {
      if (macedonian_leap_year (y))
         mp++;
      }
   
   dp = (long) (date->day);
   jdl = yp + mp + dp;
   jd = (double) jdl;

   if (jd < 1607709.0)
      return (0.0);
         
   return (jd);
}

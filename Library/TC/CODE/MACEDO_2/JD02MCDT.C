/* jd02mcdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to its corresponding Macedonian
   calendar date.
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to a Macedonian
      date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the Macedonian
      date desired.
   
   NOTES:
   1. This routine returns a date of {0, 0, 0} for JD#'s prior to the
      epoch of JD# 1607709 (-311 SEP 01). This routine also returns a date 
      of {0, 0, 0} for any date produced which is invalid in the Macedonian 
      calendar.

   2. This routine assumes the Macedonian calendar, which consists 
      of 12 months with the following month lengths:
      
      {30, 31, 30, 31, 31, 28, 31, 30, 31, 30, 31, 31}
      
      The new year occurs on 1 September (Julian). An intercalary day is 
      inserted at the end of the sixth month in leap years.
*/

#include "scdtl_2.h"
#include "macedo_2.h"

struct DATE_INFO JD0_to_macedonian_date (double jd)
{
   int y4, y4r, y1, y1r, i;
   int tab [13] = {0, 30, 61, 91, 122, 153, 181, 
                   212, 242, 273, 303, 334, 365}; 
   long jdl;
   struct DATE_INFO date;

   date.year = 0;
   date.month = 0;
   date.day = 0;
   
   if (jd < 1607709.0)
      return (date);
       
   jdl = (long) jd - 1607708L;
   y4 = (int) (jdl / 1461L);
   y4r = (int) (long_mod (jdl, 1461L));
   
   if (y4r > 1095)
      {
      y1 = 3;
      y1r = y4r - 1095;
      }
   else
      {
      if (y4r > 730)
         {
         y1 = 2;
         y1r = y4r - 730;
         }
      else
         {
         if (y4r > 365)
            {
            y1 = 1;
            y1r = y4r - 365;
            }
         else
            {
            y1 = 0;
            y1r = y4r;
            }   
         }   
      }
      
   date.year = (y4 * 4) + y1 + 1;

   if (macedonian_leap_year (date.year))
      {
      for (i = 6; i < 13; i++)
          tab [i]++;
      }
      
   i = 0;
   
   while (y1r > tab [i])
         i++;
         
   date.month = i;
   date.day = y1r - tab [i - 1];          

/* Correction for incorrect remainder at end of 1461 day cycle. */

   if ((date.month == 0) && (date.day < 1))
      {
      date.year--;
      date.month = 12;
      date.day = 31;
      }

   if (!valid_date_macedonian (&date))
      {
      date.year = 0;
      date.month = 0;
      date.day = 0;
      }

   return (date);
}

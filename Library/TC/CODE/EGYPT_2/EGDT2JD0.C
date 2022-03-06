/* egdt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number corresponding to a given
   date in the ancient Egyptian calendar.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      for which the corresponding Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number for the
      input date.
      
   NOTES:
   1. The routine intercepts invalid dates, and returns a value of
      zero. No warning is issued in this case, and no other validation
      is performed.
      
   2. The offset may be selected. See the header file, "egypt_1.h" for
      defined values and instructions for use.      
*/

#include "egypt_2.h"

double egyptian_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   long jdl, y, m, d;
   
   y = (long) date->year;
   m = (long) date->month;
   d = (long) date->day;

   if (!valid_date_egyptian (date))
      return (0.0);
         
   jdl = (y * 365L) + ((m - 1L) * 30L) + d + EGYPT_OFFSET - 1L;
   jd = (double) jdl;
   
   return (jd);
}

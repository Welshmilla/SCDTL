/* aldt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number corresponding to a given
   date in the Alexandrian calendar.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      for which the corresponding Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number for the
      input date.
      
   NOTES:
   1. The epoch given by Hatcher is -5492 AUG 29 (JD# -284654).
   
   2. This routine validates the input date, and returns a JD# of zero
      for invalid dates.
*/

#include "alexan_2.h"

double alexandrian_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   int q, r;
   long tab1 [4] = {1095L, -1L, 364L, 729L};
   long jdl;

   if (!valid_date_alexandrian (date))
      return (0.0);

   q = (date->year - 1) / 4;   /* completed quads */
   jdl = (long) (q) * 1461L;   /* days in completed quads */
   r = date->year % 4;         /* year # within a quad, 0 thru 3 */
   jdl += tab1 [r];            /* days in completed years */
   jdl += (long) (((date->month - 1) * 30) + date->day);   
   jdl += -284654L;
      
   jd = (double) jdl;
   
   return (jd);
}

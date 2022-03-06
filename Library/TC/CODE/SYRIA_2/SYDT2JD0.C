/* sydt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number corresponding to a given
   date in the Syrian calendar.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      for which the corresponding Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number for the
      input date.
      
   NOTES:

   1. The SCDTL default epoch is the epoch date supplied by Hatcher,
      01 OCT -311 (Julian), JD# 1607739.
   
   2. This routine uses the Hatcher generalized equations, described
      by D. A. Hatcher in "Generalized Equations for Julian Day Numbers
      and Calendar Dates", Quarterly Journal of the Royal Astronomical
      Society, v26, 1985, pages 151-155, but adds corrections for errors 
      in the equations for months 1 through 5.
*/

#include "scdtl_2.h"
#include "syria_2.h"

double syrian_date_to_JD0 (struct DATE_INFO *date)
{   
   double jd;
   long yp, mp, dp, jdl, y, m, d;

   y = (long) (date->year);
   m = (long) (date->month);
   d = (long) (date->day);
   
   yp = y + 4405L - ((17L - m) / 12L);
   mp = long_mod ((m - 6L), 12L);
   dp = d - 1L;
   jdl = ((1461L * yp) / 4L) + (((153L * mp) + 2L) / 5L) + dp - 1401L;

/* Error correction for output of Hatcher equations for months 1 - 5. */
    
   if ( (m == 1L) || (m == 3L) || (m == 4L) )
      jdl += 366L;
   else
      {
      if ( (m == 2L) || (m == 5L) )
         jdl += 367L;
      }   
 
   jd = (double) jdl;
   
   return (jd);     
}

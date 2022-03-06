/* khdt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number corresponding to a given
   date in the Khwarizmian calendar.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      for which the corresponding Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number for the
      input date.
      
   NOTES:

   1. Julian Day number conversions are based on the values in D.A. Hatcher, 
      Quarterly Journal of the Royal Astronomical Society, volume 26, 
      number 2, 1985, pages 151-155.
*/

#include "dateinfo.h"

double khwarizmian_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   long jdl, yp, mp, dp;

   yp = (long) date->year + 5348L - (long) ((13 - date->month) / 13);
   mp = (long) ((date->month - 1) % 13);
   dp = (long) (date->day - 1);
   jdl = (365L * yp) + (30L * mp) + dp - 317L;
   jd = (double) jdl;
   
   return (jd);
}

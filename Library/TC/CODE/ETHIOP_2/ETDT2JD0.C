/* etdt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number corresponding to a given
   date in the Ethiopian calendar.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      for which the corresponding Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number for the
      input date.
      
   NOTES:

   1. Historical information is from "The Book of Calendars" by Frank Parise.
      Julian Day number conversions are based on the values in D.A. Hatcher, 
      Quarterly Journal of the Royal Astronomical Society, volume 26, 
      number 2, 1985, pages 151-155. The values are corrected as indicated.
      
   2. The epoch given by Parise is 7 AUG 29, while that given by Hatcher 
      is 8 AUG 29 (JD# 1724221). The Hatcher value is used here.
*/

#include "dateinfo.h"

double ethiopian_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   long jdl, yp, mp, dp;

   yp = (long) date->year + 4720L - (long) ((12 - date->month) / 12);
   
/* 
   Change the value of 'n' in Hatcher equation from 12 to 13 
   for next line to use month 13 correctly.
*/
   
   mp = (long) ((date->month - 1) % 13);
   dp = (long) (date->day - 1);
   jdl = ((1461L * yp) / 4L) + (30L * mp) + dp - 124L;
   jd = (double) jdl;
   
   return (jd);
}

/* ardt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number corresponding to a given
   date in the Armenian Era calendar.
   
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
      number 2, 1985, pages 151-155.
      
   2. The epoch given by Parise is 09 JUL 552 (JD# 1922866), while that
      given by Hatcher is 11 JUL 552 (JD# 1922868). The value of 'j' in
      Hatcher's equations is therefore 317 for his epoch value, and 319
      for Parise's epoch value.   
*/

#include "dateinfo.h"

double armenian_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   long jdl, yp, mp, dp;

   yp = (long) date->year + 5268L - (long) ((13 - date->month) / 13);
   mp = (long) ((date->month - 1) % 13);
   dp = (long) (date->day - 1);
   jdl = (365L * yp) + (30L * mp) + dp - 319L;
   jd = (double) jdl;
   
   return (jd);
}

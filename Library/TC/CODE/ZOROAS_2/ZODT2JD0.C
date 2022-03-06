/* zodt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number corresponding to a given
   date in the Zoroastrian Era calendar.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      for which the corresponding Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number for the
      input date.
      
   NOTES:

   1. Historical information is from "The Book of Calendars" by Frank Parise.
      Julian Day number conversions are based on the generalized equations 
      in D.A. Hatcher, Quarterly Journal of the Royal Astronomical Society, 
      volume 26, number 2, 1985, pages 151-155. Hatcher does not supply 
      values for this calendar, but they can be determined.

   2. The epoch given by Parise in his introductory text is 03 MAR -388,
      (JD# 1579403), while that given in the table is 03 MAR -387, one
      year later, or JD# 1579768. The table value is used for the epoch.
      
      It should be noted that most authorities give a considerably earlier
      date for Zoroaster. The "Encyclopedia Americana", International Edition,
      volume 29, Grolier, Inc., Danbury, CT, 1982, in its article 'Zoroaster',
      page 812, for example, gives, "b. 630/618 B.C.; d. 553/541 B.C.".
*/

#include "dateinfo.h"

double zoroaster_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   long jdl, yp, mp, dp;

   yp = (long) date->year + 4328L - (long) ((13 - date->month) / 13);
   mp = (long) ((date->month - 1) % 13);
   dp = (long) (date->day - 1);
   jdl = (365L * yp) + (30L * mp) + dp - 317L;
   jd = (double) jdl;
   
   return (jd);
}

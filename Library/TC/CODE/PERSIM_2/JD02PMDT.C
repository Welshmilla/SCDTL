/* jd02pmdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to its corresponding Persian
   mobile Yazdejird Era calendar date.
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to a Persian
      mobile Yazdejird Era date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the Persian
      mobile Yazdejird Era date desired.
   
   NOTES:
   1. This routine does not validate the inputs. 

   2. This routine assumes the Persian mobile Yazdejird Era calendar, which 
      consists of 12 months of 30 days, and an epagomenal period of 5 days, 
      making a total of 365 days. The epagomenal period is designated as 
      a 9th month, with days numbered 1 to 5.
      
*/

#include "scdtl_2.h"

struct DATE_INFO JD0_to_persim_date (double jd)
{
   long yp, mp, dp, jp, tp;
   struct DATE_INFO date;
 
   jp = (long) jd + 77L;
   yp = jp / 365L;
   tp = long_mod (jp, 365L);
   mp = tp / 30L;
   dp = long_mod (tp, 30L);
   date.day = (int) (dp + 1L);
   date.month = (int) (long_mod (mp + 9L, 13L) + 1L);
   date.year = (int) (yp - 5348L) + ((22 - date.month) / 13);

   return (date);
}

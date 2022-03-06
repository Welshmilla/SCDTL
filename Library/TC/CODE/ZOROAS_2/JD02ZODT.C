/* jd02zodt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to its corresponding Zoroastrian
   Era calendar date.
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to a Zoroastrian
      Era date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the Zoroastrian
      Era date desired.
   
   NOTES:
   1. This routine does not validate the inputs. 

   2. This routine assumes the Zoroastrian Era calendar, which consists 
      of 12 months of 30 days, and an epagomenal period of 5 days, making
      a total of 365 days. The epagomenal period is designated as a 13th
      month, with days numbered 1 to 5.
      
   3. The epoch given by Parise in his introductory text is 03 MAR -388,
      (JD# 1579403), while that given in the table is 03 MAR -387, one
      year later, or JD# 1579768. The table value is used for the epoch.
*/

#include "scdtl_2.h"

struct DATE_INFO JD0_to_zoroaster_date (double jd)
{
   long yp, mp, dp, jp, tp;
   struct DATE_INFO date;
 
   jp = (long) jd + 317L;
   yp = jp / 365L;
   tp = long_mod (jp, 365L);
   mp = tp / 30L;
   dp = long_mod (tp, 30L);
   date.day = (int) (dp + 1L);
   date.month = (int) (long_mod (mp, 13L) + 1L);
   date.year = (int) (yp - 4328L) + ( (13 - date.month) / 13);

   return (date);
}

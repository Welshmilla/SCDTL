/* jd02ardt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to its corresponding Armenian
   Era calendar date.
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to a Armenian
      Era date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the Armenian
      Era date desired.
   
   NOTES:
   1. This routine does not validate the inputs. 

   2. This routine assumes the Armenian Era calendar, which consists 
      of 12 months of 30 days, and an epagomenal period of 5 days, making
      a total of 365 days. The epagomenal period is designated as a 13th
      month, with days numbered 1 to 5.
      
   3. The epoch given by Parise is 09 JUL 552 (JD# 1922866), while that
      given by Hatcher is 11 JUL 552 (JD# 1922868). The value of 'j' in
      Hatcher's equations is therefore 317 for his epoch value, and 319
      for Parise's epoch value.
*/

#include "scdtl_2.h"

struct DATE_INFO JD0_to_armenian_date (double jd)
{
   long yp, mp, dp, jp, tp;
   struct DATE_INFO date;
 
   jp = (long) jd + 319L;
   yp = jp / 365L;
   tp = long_mod (jp, 365L);
   mp = tp / 30L;
   dp = long_mod (tp, 30L);
   date.day = (int) (dp + 1L);
   date.month = (int) (long_mod (mp, 13L) + 1L);
   date.year = (int) (yp - 5268L) + ((13 - date.month) / 13);

   return (date);
}

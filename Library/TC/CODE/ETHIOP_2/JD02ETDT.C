/* jd02etdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to its corresponding Ethiopian
   calendar date.
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to a Ethiopian
      date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the Ethiopian
      date desired.
   
   NOTES:
   1. This routine does not validate the inputs. 

   2. This routine assumes the Ethiopian calendar, which consists 
      of 12 months of 30 days, and an epagomenal period of 5 or 6 days.
      The epagomenal period is designated as a 13th month, with days 
      numbered 1 to 5, or 1 to 6 in leap years.
      
   3. The epoch given by Parise is 7 AUG 29, while that given by Hatcher 
      is 8 AUG 29 (JD# 1724221). The Hatcher value is used here.
      
   4. The conversions is based upon the Hatcher equations, with corrections
      as indicated for month 13.   
*/

#include "scdtl_2.h"

struct DATE_INFO JD0_to_ethiopian_date (double jd)
{
   long yp, mp, dp, jp, tp, t1;
   struct DATE_INFO date;
 
   jp = (long) jd + 124L;
   t1 = ((4L * jp) + 3L);
   yp = t1 / 1461L;
   tp = (long_mod (t1, 1461L)) / 4L;
   mp = tp / 30L;
   dp = long_mod (tp, 30L);
   date.day = (int) (dp + 1L);
   
/* 
   Change the value of 'n' in Hatcher equation from 12 to 13 
   for next line, to obtain month 13, not 1.
*/

   date.month = (int) (long_mod (mp, 13L) + 1L);
   date.year = (int) (yp - 4720L) + ((12 - date.month) / 12);

   return (date);
}

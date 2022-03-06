/* jd02aldt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to its corresponding Alexandrian
   calendar date.
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to a Alexandrian
      date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the 
      Alexandrian date desired.
   
   NOTES:
   1. Values of 'jd' less than -284654.0 represent dates prior to the
      epoch of the Alexandrian calendar, and cause the routine to return
      a date of all zeroes. No other validation is performed, and no
      other warning is issued in this case.

   2. This routine assumes the Alexandrian calendar, which consists 
      of 12 months of 30 days, and an epagomenal period of 5 or 6 days.
      The epagomenal period is designated as a 13th month, with days 
      numbered 1 to 5, or 1 to 6 in leap years. The third year of a quad 
      (1461-day period of 4 years) is the leap year.
      
   3. The epoch given by Hatcher is JD# -284654, or -5492 AUG 29.

*/

#include "scdtl_2.h"

struct DATE_INFO JD0_to_alexandrian_date (double jd)
{
   long jdl, q, r, delta;
   struct DATE_INFO date;

   date.year = 0;
   date.month = 0;
   date.day = 0;
   
   jdl = (long) jd;
   
   if (jdl < -284654L)
      return (date);

   delta = jdl + 284655L;        /* number of days elapsed since epoch */
   q = delta / 1461L;            /* number of complete quads           */
   r = delta - (q * 1461L);      /* number of days outside unit quads  */
   date.year = (int) (q * 4L);   /* year, complete quads only          */
   
   if (r < 366L)                 /* year 1 of quad */
      date.year++;
   else
      {
      if (r < 731L)              /* year 2 of quad */
         {
         date.year += 2;
         r -= 365L;
         }
      else
         {
         if (r < 1097L)          /* year 3 of quad */
            {
            date.year += 3;
            r -= 730L;
            }
         else                    /* year 4 of quad */
            {
            date.year += 4;
            r -= 1096L;
            }   
         }   
      }

   if (r == 0L)             /* special case - last day of complete quad */
      {
      date.year--;
      date.month = 13;
      date.day = 5;
      }
   else
      {
      date.month = (int) (((r - 1L) / 30L) + 1L);
      date.day = (int) (long_mod (r, 30L));
      
      if (date.day == 0)
         date.day = 30;
      }
             
   return (date);
}

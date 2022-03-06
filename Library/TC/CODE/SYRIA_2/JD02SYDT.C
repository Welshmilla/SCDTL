/* jd02sydt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to its corresponding Syrian
   calendar date.
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to a Syrian
      date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the Syrian
      date desired.
   
   NOTES:
   1. This routine uses the Hatcher generalized equations, as described
      by D. A. Hatcher in "Generalized Equations for Julian Day Numbers
      and Calendar Dates", Quarterly Journal of the Royal Astronomical 
      Society, v26, 1985, pages 151-155.
*/

#include "scdtl_2.h"
#include "syria_2.h"

struct DATE_INFO JD0_to_syrian_date (double jd)
{
   long jdl, jp, yp, tp, mp, dp, ml, xl;
   struct DATE_INFO date;
                     
   jdl = (long) jd;
   jp = jdl + 1401L;
   xl = (4L * jp) + 3L;
   yp = xl / 1461L;
   tp = (long_mod (xl, 1461L)) / 4L;
   xl = (5L * tp) + 2L;
   mp = xl / 153L;
   dp = (long_mod (xl, 153L)) / 5L;
   date.day = (int) dp + 1;
   ml = long_mod ((mp + 5L), 12L) + 1L;
   date.month = (int) ml;
   date.year = (int) (yp - 4405L + ((17L - ml) / 12L));
    
   return (date);   
}

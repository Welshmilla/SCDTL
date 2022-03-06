/* jd02frc.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a Julian Day number to its corresponding date in the French 
   Revolutionary, or Republican, calendar (FRC) system. 

   INPUTS:
   1. jd, type double, the Julian Day number for which the corresponding 
      FRC date is desired.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, which contains the 
      date in the French Revolutionary calendar corresponding to the
      Julian Day input.
      
   NOTES:
   
   1. The equations are derived from the general equations given by
      D.A. Hatcher (Quarterly Journal of the Royal Astronomical Society,
      volume 26, number 2 (1985), pages 151-155). The values for the 
      French Revolutionary calendar are those given by J.P. Parisot 
      in the Quarterly Journal of the Royal Astronomical Society, volume 27,
      number 3 (1986), pages 506-507.

*/

#include "dateinfo.h"

struct DATE_INFO JD0_to_frc_date (double jd0)
{
   int mi;
   long jdl, xl, yp, tp, t1, mp, dp, m1;
   struct DATE_INFO date;
   
   jdl = (long) jd0 + 111L;
   xl = (jdl * 4L) + 3L;
   yp = xl / 1461L;
   t1 = xl - (yp * 1461L);
   tp = t1 / 4L;
   mp = tp / 30L;
   dp = tp - (mp * 30L);
   date.day = (int) (dp + 1L);
   m1 = mp - (mp / 13L) * 13L;
   date.month = (int) (m1 + 1L);
   mi = (13 - date.month) / 13;
   date.year = (int) (yp - 6504L) + mi;
   
   return (date);
}

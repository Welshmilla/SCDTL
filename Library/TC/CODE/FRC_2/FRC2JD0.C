/* frc2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a date in the French Revolutionary, or Republican, calendar
   (FRC) to its corresponding Julian Day number.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, which contains the 
      date in the French Revolutionary calendar to be converted.
   
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number of the
      date input.
      
   NOTES:
   
   1. The equations are derived from the general equations given by
      D.A. Hatcher (Quarterly Journal of the Royal Astronomical Society,
      volume 26, number 2 (1985), pages 151-155). The values for the 
      French Revolutionary calendar are those given by J.P. Parisot 
      in the Quarterly Journal of the Royal Astronomical Society, 
      volume 27, number 3 (1986), pages 506-507.
*/

#include "dateinfo.h"

double frc_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   long jdl, y, m, d;
   
   y = (long) date->year + 6504L;
   m = (long) ((date->month - 1) % 13);
   d = (long) (date->day - 1);
   
   jdl = ((y * 1461L) / 4L) + (m * 30L) + d - 111L;
   jd = (double) jdl;
   
   return (jd); 
}

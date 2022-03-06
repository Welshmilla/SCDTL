/* cpdt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number which corresponds to a given
   date in the Egyptian Coptic calendar system.
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure, which contains the
      input date for which the Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number which
      corresponds to the input date.
      
   NOTES:
   1. The routine intercepts dates which are invalid in the Egyptian
      Coptic calendar system, and returns '0.0' for them. This value 
      antedates the usual (or any other reasonable) value for the zero 
      point for this calendar system.
      
   2. The Julian Day number returned is entirely compatible with the
      JD0 convention used by the rest of the SCDTL system.
*/

#include "coptic_2.h"

double coptic_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   long jdl, g4, rem, y, m, d;

   y = (long) date->year;
   m = (long) date->month;
   d = (long) date->day;
   
   g4 = y / 4L;
   rem = y - (g4 * 4L);

   if (!valid_date_coptic (date))
      return (0.0);
       
   jdl = (g4 * 1461L) + (rem * 365L) + ((m - 1L) * 30L) + d + COPTIC_OFFSET;
   jd = (double) jdl;
   
   return (jd);
}

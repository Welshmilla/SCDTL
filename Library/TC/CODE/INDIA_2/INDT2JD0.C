/* indt2jd0.c 

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine converts a date in the Indian civil calendar system
   to the corresponding Julian Day number. 
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure, containing the date
      to be converted.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number 
      corresponding to the Indian civil calendar system date given 
      as the input.
   
   NOTES:
   1. Dates prior to 'Saka Era 1 Caitra 1', that is, year 1, month 1, 
      day 1, are invalid. 

   2. This routine does not validate the input. Use the routine 
      'valid_date_indian ()' in this series to validate dates in 
      the Indian civil calendar system.

   3. The formula for calculating the conversion is based on the one
      printed on page 605 of the 'Explanatory Supplement to the 
      Astronomical Almanac', P. Kenneth Seidelmann (editor), University
      Science Books, Mill Valley, CA, ISBN 0-935702-68-7.
      
   4. The Julian Day number returned by this routine is completely
      compatible with the Julian Day number convention used by all other
      routines in the SCDTL system, and may be used directly for 
      conversions to other systems.
*/

#include "india_2.h"

double indian_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   long jdl, y, m, d;
   
   y = (long) date->year;
   m = (long) date->month;
   d = (long) date->day;
   
   jdl = 365L * y + (y + 78L - 1L / m) / 4L + 31L * m - (m + 9L) / 11L 
        - (m / 7L) * (m - 7L) - (3L * ((y + 78L - 1L / m) / 100L + 1L)) / 4L 
        + d + 1749579L;
      
   jd = (double) jdl;
        
   return (jd);     
}

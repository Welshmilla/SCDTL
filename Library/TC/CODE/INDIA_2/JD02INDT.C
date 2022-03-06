/* jd02indt.c 

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine converts a Julian Day number to the corresponding date
   in the Indian civil calendar system.

   INPUTS:
   1. jd, type double, the Julian Day number to be converted to a date
      in the Indian civil calendar system.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date in
      the Indian civil calendar system corresponding to the Julian Day 
      number input.
      
   NOTES:
   1. Values of 'jd' less than 1749995.0 are invalid as inputs to this 
      routine. This Julian Day number corresponds to the beginning of 
      the Saka Era, and dates prior to that epoch are invalid in the
      Indian civil calendar system.
      
      The routine intercepts these values, and sets them to 1749995. 
      No warning is issued in this case, and no other validation is 
      performed. Use the routine in this series, 'valid_date_indian ()' 
      to validate dates in the Indian civil calendar system.
      
   2. The algorithm used in this routine is based on the one printed in
      'The Explanatory Supplement to the Astronomical Almanac', P. Kenneth
      Seidelmann (editor), University Science Books, Mill Valley, CA,
      ISBN 0-935702-68-7, pages 605-606.
      
   3. The Julian day number accepted by this routine is compatible with
      the Julian Day format and concepts used throughout the SCDTL system,
      and may be used directly in conversions to other calendar systems
      in the SCDTL series.
*/

#include "india_2.h"

struct DATE_INFO JD0_to_indian_date (double jd)
{
   long x, n, i, j, d, m, y, jd0;
   struct DATE_INFO date;
   
   jd0 = (long) jd;
   
   if (jd0 < 1749995L)
      jd0 = 1749995L;
      
   x = jd0 + 68518L;
   n = (4L * x) / 146097L;
   x = x - (146097L * n + 3L) / 4L;
   i = (4000L * (x + 1L)) / 1461001L;
   x = x - (1461L * i) / 4L + 1L;
   j = ((x - 1L) / 31L) * (1L - x / 185L) 
       + (x / 185L) * ((x - 156L) / 30L + 5L) - x / 366L;
   d = x - 31L * j + ((j + 2L) / 8L) * (j - 5L);
   x = j / 11L;
   m = j + 2L - 12L * x;
   y = 100L * (n - 49L) + x + i - 78L;
   
   date.year = (int) y;
   date.month = (int) m;
   date.day = (int) d;
   
   return (date);
}

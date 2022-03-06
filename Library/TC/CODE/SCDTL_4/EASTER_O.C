/* easter_o.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine for producing the date of Easter for years in the Gregorian 
   calendar system.
   
   INPUTS:
   1. year, type int, the year in the Gregorian calendar for which
      the date of Easter is desired. Valid values are 1583 to 32767,
      assuming a 16-bit integer.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date
      of Easter for the desired year.
   
   NOTES:
   1. This is the Easter routine of Oudin. The algorithm is credited 
      to J.-M. Oudin, "Etude sur la Date de Paques", Bulletin Astronomique, 
      1940, (2) volume 12, pages 391-410. The citation appears in "The 
      Explanatory Supplement to the Astronomical Almanac", page 582.

   2. This routine returns a date of all zeroes for invalid years
      (years < 1583). No other validation is performed and no warning
      is issued in this case. 
      
   3. The date returned is the date of 'Western' Easter, not Easter in
      the Eastern Church tradition.
*/

#include "dateinfo.h"

struct DATE_INFO easter_oudin (int year)
{
   long c, n, y, k, i, j, x, m, d;
   struct DATE_INFO date;

   date.year = 0;
   date.month = 0;
   date.day = 0;

   if (year < 1583)
      return (date);

   y = (long) year;
   c = y / 100L;
   n = y - 19L * (y / 19L);
   k = (c - 17L) / 25L;
   i = c - c / 4L - (c - k) / 3L + 19L * n + 15L;
   i = i - 30L * (i / 30L);
   i = i - (i / 28L) * (1L - (i / 28L) * (29L / (i + 1L)) 
       * ((21L - n) / 11L));
   j = y + y / 4L + i + 2L - c + c / 4L;
   j = j - 7L * (j / 7L);
   x = i - j;
   m = 3L + (x + 40L) / 44L;
   d = x + 28L - 31L * (m / 4L);
   
   date.year = (int) y;
   date.month = (int) m;
   date.day = (int) d;
   
   return (date);   
}

/* easter_g.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date for 'Western Easter' on a given year in the Gregorian 
   calendar system. This is not the 'Eastern Easter' of the Eastern Orthodox
   churches. 
   
   INPUTS:
   1. year, type int. Assumed to be a complete year, not an abbreviated 
      2-digit year. Valid inputs range from 1583 to 32767, assuming a 16-bit
      integer. Knuth states that the algorithm is used "for any year after
      1582".
   
   OUTPUTS:
   1. d, DATE_INFO date indicating the date on which Easter falls for
      the indicated year.
      
   NOTES:
   1. Easter is defined as 'first Sunday following the first ecclesiastical
      full moon which occurs on, or after, March 21'. Due to perturbations 
      in the moon's orbit, the 'calendar moon', and not the 'true', or 
      'astronomical' moon, is used for calculation purposes.

   2. This algorithm is based on the one in D. E. Knuth, 'Fundamental 
      Algorithms', pages 155-6. Knuth lists a citation (CACM, v5, 1962, 
      pp 209-210), which is also one of his papers. The CACM paper 
      describes an ALGOL procedure for both Gregorian and Julian calendar 
      systems. The Gregorian routine listed in the 1962 paper is virtually 
      identical to this one, with the exception of the calculation of the 
      'Clavian correction' which is:
   
                z = (c - 16 - (c - 18) / 25) / 3;

      in the 1962 CACM paper.   
   
   3. This routine does not validate the input.
   
   4. 'Golden number' (g) is the number of the year in the Metonic cycle,
      used to determine the position of the moon.
      
   5. 'Gregorian correction' (x) is the number of preceding years when leap
      year was not held (e.g., 1700, 1800, etc.).
      
   6. 'Clavian correction' (z) is a correction for the Metonic cycle of 
      about 8 days every 2500 years.
      
   7. 'Epact' (e) is the age of the calendar moon at the beginning of the 
      year, and specifies when full moon occurs.
      
   8. 'Extra days' (d) specifies when Sunday occurs in March.
   
   9. The code of the form (x - (x / y) * y) performs the operation of
      'x mod y'. The value of 'y' is a controlled non-zero value in each 
      case, and the value of 'x' is non-negative, so this method works
      properly as a substitute for the integer '%' operator for the type 
      long values in this routine.
*/

#include "scdtl_1.h"

struct DATE_INFO easter_gregorian (int year)
{
   struct DATE_INFO date;
   long y, g, c, x, z, d, e, n, e1, n1, dpn;
   
   y = (long) year;
   g = (y - ((y / 19L) * 19L)) + 1L;
   c = (y / 100L) + 1L;
   x = ((3L * c) / 4L) - 12L;
   z = (((8L * c) + 5L) / 25L) - 5L;
   d = ((5L * y) / 4L) - x - 10L;
   e1 = ((11L * g) + 20L + z - x);
   e = e1 - ((e1 / 30L) * 30L);

/* The value of 'e' may be negative. The case of year = 14250, e.g.,
   produces values of g = 1, z = 40 and x = 95. The value of e1 is thus
   -24, and the 'mod' code fails to return the proper positive result.
   The following correction produces a positive value, mod 30, for 'e'.
*/
      
   while (e < 0L)
         e += 30L;
   
   if ( ((e == 25L) && (g > 11)) || (e == 24L) )
      e++;

   n = 44L - e;

   if (n < 21L)
      n += 30L;
      
   dpn = d + n;
   n1 = dpn - ((dpn / 7L) * 7L);   
   n = n + 7L - n1;
      
   if (n > 31L)
      {
      date.month = 4;
      date.day = (int) (n - 31L);
      }
   else
      {
      date.month = 3;
      date.day = (int) n;
      }
   
   date.year = year;
   
   return (date);
}

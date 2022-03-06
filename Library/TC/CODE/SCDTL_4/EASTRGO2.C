/* eastrgo2.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine for Gregorian Easter from T. H. O'Beirne, "Puzzles and
   Paradoxes". This is the second of two alternative procedures given.
   
   INPUTS:
   1. year, type int, the year in the Gregorian calendar for which
      the date of Easter is desired. Valid values are 1583 to INT_MAX.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date
      of Easter for the input year. Valid values for month and day are 
      such that no date can occur before 22 March or after 25 April.
      
   NOTES:
   1. This routine is based on Table 10b, page 180 of O'Beirne, and is
      the set of 'lower rules' which emphasize simplicity of computation 
      rather than explanatory power.
      
   2. O'Beirne states (page 178) that the algorithm is based on a procedure
      which was first given in "Nature" in 1876 by an anonymous New York 
      correspondent. On page 181, O'Beirne states that the rules of Table 
      10b are an alternative procedure which introduce 'various 
      sophistications', but are arithmetically equivalent to the rules 
      of Table 10a.
  
   3. This routine returns a date of all zeroes for years less than 1583.
      No other validation is performed, and no warning is issued in this
      case.    
*/

#include "dateinfo.h"

struct DATE_INFO easter_gregorian_obeirne_2 (int year)
{
   int a, b, c, d, e, f, g, h, j, k, m, n, p, q, t;
   struct DATE_INFO date;

   date.year = 0;
   date.month = 0;
   date.day = 0;
   
   if (year < 1583)
      return (date);
   
   b = year / 100;
   c = year % 100;
   a = ((5 * b) + c) % 19;
   t = ((3 * b) + 75);
   d = t / 4;
   e = t % 4;
   g = ((8 * b) + 88) / 25;
   h = ((19 * a) + d - g) % 30;
   m = (a + (11 * h)) / 319;
   t = 300 - (60 * e) + c;
   j = t / 4;
   k = t % 4;
   f = ((2 * j) - k - h + m) % 7;
   t = (h - m + f + 110);
   n = t / 30;
   q = t % 30;
   p = (q + 5 - n) % 32;
   
   date.year = year;
   date.month = n;
   date.day = p;
   
   return (date);
}

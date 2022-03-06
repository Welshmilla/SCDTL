/* eastergm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   INPUTS:
   1. year, type int, the year in the Gregorian calendar for which the
      date of Easter is desired. Valid values are 1583 to INT_MAX.
     
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date of
      Easter for the given year.
     
   NOTES:
   1. This Gregorian Easter routine is given by Jean Meeus in his book,
   "Astronomical Algorithms", Willmann-Bell, Inc., Richmond, VA, 1991, 
   ISBN 0-943396-35-2, pages 67-68.
  
   Meeus states that the routine is given by Spencer Jones in "General
   Astronomy", pages 73-74 of the 1922 edition. Meeus further notes that
   the routine was published again in the Journal of the British 
   Astronomical Association, volume 88, page 91, December 1977, where it
   it is stated that the method was devised in 1876, and appeared in
   Butcher, "Ecclesiastical Calendar".
  
   Meeus states that the routine is valid for all Gregorian years, 
   i.e., year > 1582.

   2. The routine returns a date of all zeroes for invalid years,
      i.e., year < 1583. No other validation is performed, and no
      warning is issued in this case.
*/

#include "dateinfo.h"

struct DATE_INFO easter_gregorian_meeus (int year)
{
   int a, b, c, d, e, f, g, h, i, k, x, m, n, p, q;
   struct DATE_INFO date;

   date.year = 0;
   date.month = 0;
   date.day = 0;
   
   if (year < 1583)
      return (date);
      
   a = year % 19;
   b = year / 100;
   c = year % 100;
   d = b / 4;
   e = b % 4;
   f = (b + 8) / 25;
   g = (b - f + 1) / 3;
   h = ((19 * a) + b - d - g + 15) % 30;
   i = c / 4;
   k = c % 4;
   x = (32 + (2 * e) + (2 * i) - h - k) % 7;
   m = (a + (11 * h) + (22 * x)) / 451;
   q = (h + x - (7 * m) + 114);
   n = q / 31;
   p = q % 31;
   
   date.year = year;
   date.month = n;
   date.day = (p + 1);
   
   return (date);   
}

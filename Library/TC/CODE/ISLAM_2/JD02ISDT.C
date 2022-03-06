/* jd02isdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to its corresponding Islamic 
   calendar date.
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to an Islamic 
      date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the Islamic 
      date desired.
   
   NOTES:
   1. Dates before the initial date indicated by the starting epoch are 
      invalid, since they would result in Islamic dates before A.H. 1 
      Muharram 1 (that is, year 1, month 1, day 1), which are invalid.
      
   2. This routine does not completely validate the inputs. If a Julian 
      Day number is used which predates the valid epoch indicated, then 
      the Julian Day is set to the beginning of that epoch. No warning is 
      issued in this case.

   3. The 'epoch_start' routine is used to supply the selected starting
      epoch. The appropriate values are defined in the header file,
      "islam_1.h".
      
   4. This routine is essentially the one given on page 605 of the 
      "Explanatory Supplement to the Astronomical Almanac".   
*/

#include "islam_2.h"

struct DATE_INFO JD0_to_islamic_date (double jd)
{
   long jdl, jd0, m,d, y, l, n, j;
   struct DATE_INFO date;
 
   jd0 = epoch_start (EPOCH_DEFAULT);
   jdl = (long) jd;

   if (jdl < jd0)
      jdl = jd0;
   
   l = jdl - jd0 + 10632L;
   n = (l - 1L) / 10631L;
   l = l - 10631L * n + 354L;
   j = ((10985L - l) / 5316L) * ((50L * l) / 17719L) 
       + (l / 5670L) * ((43L * l) / 15238L);
   l = l - ((30L - j) / 15L) * ((17719L * j) / 50L) 
       - (j / 16L) * ((15238L * j) / 43L) + 29L;
   m = (24L * l) / 709L;
   d = l - (709L * m) / 24L;
   y = 30L * n + j - 30L;

   date.year = (int) y;
   date.month = (int) m;
   date.day = (int) d;

   return (date);
}

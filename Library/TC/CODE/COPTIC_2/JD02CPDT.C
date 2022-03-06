/* jd02cpdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine in the Egyptian Coptic calendar system which returns the
   corresponding date in the Egyptian Coptic calendar system for a 
   given Julian Day number.
   
   INPUTS:
   1. jd, type double, the Julian Day number for which the Egyptian
      Coptic date is desired.
         
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the date
      corresponding to the Julian Day number input.
      
   NOTES:
   1. The routine intercepts values of 'jd' less than the zero point for
      the Egyptian Coptic calendar, and returns a date of all zeroes for
      these values.

   2. In the event of an internal error, the routine returns an all-zero
      date. No warning is issued in this case, and no other validation is
      performed.
      
   3. The last day of the 1461 days in a 4-year group is the intercalary 
      day. Thus, a day count, modulo 1461, leaves a remainder of 0 through 
      1460, and therefore, a remainder of zero represents the last day, 
      day 1461. This is a consequence of the definition of day 0, year 0. 
      The day 1461 is the last day of the previous 4-year group.   
      
   4. The Julian Day number input is entirely compatible with the
      JD0 convention used by the rest of the SCDTL system.   
*/

#include "coptic_2.h"

struct DATE_INFO JD0_to_coptic_date (double jd)
{
   int rem, m, d, i, stop;
   int mtab [14] = {  0,  30,  60,  90, 120, 150, 180, 
                    210, 240, 270, 300, 330, 360, 366};
   long jdl, jd0, g4, y;
   struct DATE_INFO date;
   
   date.year = 0;
   date.month = 0;
   date.day = 0;
   
   jdl = (long) jd;
   jd0 = COPTIC_OFFSET;
   
   if (jdl <= jd0)
      return (date);         

   jdl -= jd0;
   g4 = jdl / 1461L;
   rem = (int) (jdl - (g4 * 1461L));
   y = g4 * 4L;

   if (rem == 0)
      {
      date.year = (int) (y - 1L);
      date.month = 13;
      date.day = 6;
      return (date);
      }
   
   while (rem > 365)
         {
         y++;
         rem -= 365;
         }
 
   i = 0;
   stop = 0;
   
   while (stop == 0)
         {
         i++;
         
         if (i > 13)
            return (date);   /* internal error - returns zeroes */
         else
            {
            if (rem <= mtab [i])
               {
               m = i;
               d = rem - mtab [i - 1];
               stop = 1;
               }
            }   
         }
         
   date.year = (int) y;
   date.month = m;
   date.day = d;
   
   return (date);          
}

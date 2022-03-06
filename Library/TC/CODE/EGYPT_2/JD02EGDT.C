/* jd02egdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to its corresponding ancient
   Egyptian calendar date.
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to an Egyptian 
      date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the Egyptian 
      date desired.
   
   NOTES:
   1. Dates before the initial date indicated by the starting epoch are 
      not necessarily invalid, since we have no firm information regarding
      the actual inception of the Egyptian calendar.
      
   2. This routine does not validate the inputs. If a Julian Day number 
      is input which predates the epoch used, then the routine returns
      a date of all zeroes.

   3. The 'EGYPT_OFFSET' value is used to supply the selected starting
      epoch. The appropriate values are defined in the header file,
      "egypt_1.h".

   4. The routine returns a date of all zeroes, in the event of an 
      internal error which would cause erroneous array subscripting.
      
   5. This routine assumes the ancient Egyptian calendar, which consists 
      of 12 months of 30 days, and an epagomenal period of 5 days, making
      a total of 365 days. The epagomenal period is designated as a 13th
      month, with days numbered 1 to 5.   
      
   6. Note that this routine returns '0' for the first year. This is done
      in conformance with the astronomical year used with the Western 
      calendar, which allows arithmetic calculations to use the year number
      directly. The year number returned is simply an indicator of the
      number of years elapsed since the benchmark date.
*/

#include "egypt_2.h"

struct DATE_INFO JD0_to_egyptian_date (double jd)
{
   int rem, m, d, stop, i;
   int tab [14] = {  0,  30,  60,  90, 120, 150, 180, 
                   210, 240, 270, 300, 330, 360, 365};
   long jdl, jd0, y;
   struct DATE_INFO date;
 
   jd0 = EGYPT_OFFSET;
   jdl = (long) jd;

   if (jdl < jd0)
      {
      date.year = 0;
      date.month = 0;
      date.day = 0;
      
      return (date);
      }

   jdl -= jd0;
   y = jdl / 365L;
   rem = (int) (jdl - (y * 365L));   
   rem++;

   i = 0;
   stop = 0;
   
   while (stop == 0)
         {
         i++;
         
         if (i > 13)
            {
            stop = 1;
            y = 0L;
            m = 0;
            d = 0;
            }
         else
            {
            if (rem <= tab [i])
               {
               m = i;
               d = rem - tab [i - 1];
               stop = 1;
               }
            }   
         }

   date.year = (int) y;
   date.month = m;
   date.day = d;

   return (date);
}

/* md02madt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Martian Day number to its corresponding Martian
   calendar date.
   
   INPUTS:
   1. md, type double, the Martian Day number to convert to a Martian
      date. Valid values are greater than 0.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the Martian
      calendar date corresponding to the Martian Day number input.
   
   NOTES:
   1. This routine returns a date of all zeroes for inputs which are not
      greater than zero. No other validation is performed, and no warning
      is issued in this case. 

   2. This routine assumes the conventions of the Martian calendar and the
      Martian Day number. The Martian Day number is analogous to the Terran
      Julian Day number. Any fractional part of the input is ignored, so
      the input is considered to be noon of the date in question.
      
   3. The epoch is assumed to be Martian year 1, month 1, day 1. No 
      assignment to an equivalent Terran date is necessary.
      
   4. The variables used in the algorithm have the following meanings:
      
      e = number of complete marbimills
      a = number of dars not in complete marbimills
      b = number of complete mards
      c = number of dars not in complete mards
      f = number of dars not in complete yars
      tab1 = array of number of dars prior to given yar in a mard
      tab2 = array of number of dars prior to given mensar in a yar.
      
      where:

      dar = Martian day
      mensar = Martian month
      yar = Martian year      
      marbimill = Martian bi-millennium, a unit of 2000 yars.
      mard = Martian decade, a unit of 10 yars.
*/

#include "mars_2.h"

struct DATE_INFO MD0_to_martian_date (double md)
{
   int tab1 [11] = {0, 669, 1337, 2006, 2674, 3343, 
                    4011, 4680, 5348, 6017, 6686};
   int tab2 [13] = {0, 56, 112, 167, 223, 279, 
                    334, 390, 446, 501, 557, 613, 668};
   int stop, i, b, c, f, e;
   long a, mdl;
   struct DATE_INFO date;
   
   date.year = 0;
   date.month = 0;
   date.day = 0;

   if (md < 1.0)
      return (date);

/* Check for MD# of last representable date, 32767/12/56. */

   if (md > 21908000.0) 
      return (date);      
   
   mdl = (long) md;
   e = (int) (mdl / 1337199L);
   a = mdl % 1337199L;
   b = (int) (a / 6686L);
   c = (int) (a - ((long) b * 6686L));
   
/* Following section for special case of multiples of 6686 days */ 
  
   if (c == 0)
      {
      date.year = (e * 2000) + (b * 10);
      date.month = 12;
      
      if (martian_leap_year (date.year))
         date.day = 56;
      else
         date.day = 55;
         
      return (date);      
      }
         
   i = 0;
   stop= 0;
   
   while (!stop)
         {
         if (tab1 [i] < c)
            i++;
         else
            stop = 1;   
         }
         
   date.year = (e * 2000) + (b * 10) + i;
   
   if (martian_leap_year (date.year))
      tab2 [12]++;
      
   f = c - tab1 [i - 1];
   i = 0;
   stop = 0;
   
   while (!stop)
         {
         if (tab2 [i] < f)
            i++;
         else
            stop = 1;   
         }
         
   date.month = i;
   date.day = f - tab2 [i - 1];
         
   return (date);
}

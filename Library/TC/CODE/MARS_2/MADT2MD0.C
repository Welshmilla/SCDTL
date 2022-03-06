/* madt2md0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Routine returns the Martian Day number corresponding to a given
   date in the Martian calendar.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      for which the corresponding Martian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Martian Day number for the
      input date.
      
   NOTES:

   1. The epoch is assumed to be Martian year 1, month 1, day 1. No
      equivalent Terran date is necessary.

   2. The variables used in the algorithm have the following meanings:      
   
      a = number of complete marbimills
      b = number of complete yars not in a marbimill
      c = number of complete mards
      e = number of complete yars not in a complete mard
      s = total number of dars in 'e' above
      yn = year number for yars prior to yar of input date
      
      where:
      
      dar = Martian day
      yar = Martian year
      marbimill = Martian bi-millennium, a unit of 2000 yars.
      mard = Martian decade, a unit of 10 yars.
      
   3. The routine returns a value of '0.0' for invalid input dates. 
*/

#include "mars_2.h"

double martian_date_to_MD0 (struct DATE_INFO *date)
{
   double md;
   int y, m, d, a, b, c, e, i, yn, s, y1;
   int tab1 [12] = {0, 56, 112, 167, 223, 279, 334, 390, 446, 501, 557, 613};
   long mdl;
   
   if (!valid_date_martian (date))
      return (0.0);
      
   y = date->year;
   m = date->month;
   d = date->day;
   
   y1 = (y - 1);
   a = y1 / 2000;
   b = y1 - (2000 * a);
   c = b / 10;
   e = b - (c * 10);
   s = 0;
   
   for (i = 0; i < e; i++)
       {
       yn = y1 - i;
       
       if ((yn % 2) == 1)
          s += 669;
       else
          {
          if ((yn % 10) == 0)
             s += 669;
          else
             s += 668;   
          }   
       }
             
   mdl = (a * 1337199L) + (c * 6686L) + s + tab1 [m - 1] + d;
   md = (double) mdl;   
      
   return (md);
}
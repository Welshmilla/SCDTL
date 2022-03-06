/* date_gt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to determine whether a given date is greater than 
   a second given date, in the sense that the first date occurs 
   after the second date.
   
   INPUTS:
   1. d1, pointer to a DATE_INFO structure containing the first date.
   2. d2, pointer to a DATE_INFO structure containing the second date.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the first date
      is greater than the second date.
      
      0 = the first date IS NOT greater than the second.
      1 = the first date IS     greater than the second.
       
   NOTES:
   1. This routine does not validate the input dates.

   2. There is order to the inputs. The routine determines whether the
      relationship "d1 > d2" is true. Reversing the order of the inputs
      changes the returned value.
*/

#include "scdtl_1.h"

int date_greater (struct DATE_INFO *d1, struct DATE_INFO *d2)
{
   if (d1->year > d2->year)
      return (1);
      
   if (d1->year == d2->year)
      {
      if (d1->month > d2->month)
         return (1);
      else
         {
         if (d1->month == d2->month)
            {
            if (d1->day > d2->day)
               return (1);
            }
         }   
      }
         
   return (0);
}

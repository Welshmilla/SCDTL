/* date_eq.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to determine the equality of two dates.
   
   INPUTS:
   1. d1, pointer to a DATE_INFO structure containing the first date.
   2. d2, pointer to a DATE_INFO structure containing the second date.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the two dates 
      are equal:
      
      0 = the two dates ARE NOT equal.
      1 = the two dates ARE     equal.
   
   NOTES:
   1. This routine does not validate the input dates.

   2. There is no 'order' to the inputs. The routine only tests for 
      equality of the dates.
*/

#include "scdtl_1.h"

int date_equal (struct DATE_INFO *d1, struct DATE_INFO *d2)
{
   if (d1->year != d2->year)
      return (0);
      
   if (d1->month != d2->month)
      return (0);   
      
   if (d1->day != d2->day)
      return (0);
      
   return (1);
}

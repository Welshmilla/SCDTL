/* day_eq.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to determine whether the day of a given date is 
   equal to the day of a second given date, ignoring the year and month
   of both dates.
   
   INPUTS:
   1. d1, pointer to a DATE_INFO structure containing the first date.
   2. d2, pointer to a DATE_INFO structure containing the second date.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the day of
      the first date is equal to the day of the second date.
      
      0 = the day of the first date IS NOT equal to the second.
      1 = the day of the first date IS     equal to the second.
       
   NOTES:
   1. This routine does not validate the input dates.

   2. There is no order to the inputs. The routine determines whether 
      the relationship "d1.day == d2.day" is true. Reversing the order 
      of the inputs does not change the returned value.
*/

#include "scdtl_1.h"

int day_equal (struct DATE_INFO *d1, struct DATE_INFO *d2)
{
   if (d1->day == d2->day)
      return (1);
   else   
      return (0);
}

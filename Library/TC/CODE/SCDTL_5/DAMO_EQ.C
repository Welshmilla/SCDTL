/* damo_eq.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to determine the equality of the day and month of 
   two dates, ignoring the year.
   
   INPUTS:
   1. d1, pointer to a DATE_INFO structure containing the first date.
   2. d2, pointer to a DATE_INFO structure containing the second date.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the day and 
      month of the two dates are equal:
      
      0 = day and month of the two dates ARE NOT equal.
      1 = day and month of the two dates ARE     equal.
   
   NOTES:
   1. This routine does not validate the input dates.

   2. This routine can be used in several ways. One of the most common 
      applications is to set one of the dates to a particular day and 
      month, leaving year set to 0, or other arbitrary value; then vary 
      the other date in some way. This routine can be used as a test, 
      to determine when the second date has the particular fixed value 
      of the first.
      
   3. There is no 'order' to the inputs. The routine only tests for 
      equality of the day and month between them.
*/

#include "scdtl_1.h"

int day_and_month_equal (struct DATE_INFO *d1, struct DATE_INFO *d2)
{
   if (d1->day != d2->day)
      return (0);
      
   if (d1->month != d2->month)
      return (0);
      
   return (1);      
}

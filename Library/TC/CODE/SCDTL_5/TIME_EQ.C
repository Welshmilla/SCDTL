/* time_eq.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to determine the equality of two times.
   
   INPUTS:
   1. t1, pointer to a TIME_INFO structure containing the first time.
   2. t2, pointer to a TIME_INFO structure containing the second time.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the two times 
      are equal:
      
      0 = the two times ARE NOT equal.
      1 = the two times ARE     equal.
   
   NOTES:
   1. This routine does not validate the input times.

   2. There is no 'order' to the inputs. The routine only tests for 
      equality of the times.
*/

#include "timeinfo.h"

int time_equal (struct TIME_INFO *t1, struct TIME_INFO *t2)
{
   if (t1->hours != t2->hours)
      return (0);
      
   if (t1->minutes != t2->minutes)
      return (0);   
      
   if (t1->seconds != t2->seconds)
      return (0);
      
   return (1);
}

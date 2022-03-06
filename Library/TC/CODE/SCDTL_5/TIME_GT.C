/* time_gt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to determine whether a given time is greater 
   than a second given time, in the sense that the first time occurs 
   after the second time.
   
   INPUTS:
   1. t1, pointer to a TIME_INFO structure containing the first time.
   2. t2, pointer to a TIME_INFO structure containing the second time.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the first time
      is greater than the second time.
      
      0 = the first time IS NOT greater than the second.
      1 = the first time IS     greater than the second.
       
   NOTES:
   1. This routine does not validate the input times.

   2. There is order to the inputs. The routine determines whether the
      relationship "t1 > t2" is true. Reversing the order of the inputs
      changes the returned value.
*/

#include "timeinfo.h"

int time_greater (struct TIME_INFO *t1, struct TIME_INFO *t2)
{
   if (t1->hours > t2->hours)
      return (1);
      
   if (t1->hours == t2->hours)
      {
      if (t1->minutes > t2->minutes)
         return (1);
      else
         {
         if (t1->minutes == t2->minutes)
            {
            if (t1->seconds > t2->seconds)
               return (1);
            }
         }   
      }
         
   return (0);
}

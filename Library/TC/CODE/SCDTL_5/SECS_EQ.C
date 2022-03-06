/* secs_eq.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to determine whether the seconds of a given time is 
   equal to the seconds of a second given time, ignoring the hours and 
   minutes of both times.
   
   INPUTS:
   1. t1, pointer to a TIME_INFO structure containing the first time.
   2. t2, pointer to a TIME_INFO structure containing the second time.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the seconds of
      the first time is equal to the seconds of the second time.
      
      0 = the seconds of the first time IS NOT equal to the second.
      1 = the seconds of the first time IS     equal to the second.
       
   NOTES:
   1. This routine does not validate the input times.

   2. There is no order to the inputs. The routine determines whether 
      the relationship "t1.seconds == t2.seconds" is true. Reversing 
      the order of the inputs does not change the returned value.
*/

#include "timeinfo.h"

int seconds_equal (struct TIME_INFO *t1, struct TIME_INFO *t2)
{
   if (t1->seconds == t2->seconds)
      return (1);
   else   
      return (0);
}

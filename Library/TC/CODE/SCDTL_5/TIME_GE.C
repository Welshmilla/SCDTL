/* time_ge.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to determine whether a given time is greater 
   than or equal to a second given time, in the sense that the first 
   time either occurs after the second time, or is the same time.
   
   INPUTS:
   1. t1, pointer to TIME_INFO structure, containing the first time.
   2. t2, pointer to TIME_INFO structure, containing the second time.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the first time
      is greater than or equal to the second time.
      
      0 = the first time IS NOT greater than or equal to the second.
      1 = the first time IS     greater than or equal to the second.
       
   NOTES:
   1. This routine does not validate the input times.

   2. There is order to the inputs. The routine determines whether the
      relationship "t1 >= t2" is true. Reversing the order of the inputs
      changes the returned value.
*/

#include "scdtl_5.h"

int time_greater_or_equal (struct TIME_INFO *t1, struct TIME_INFO *t2)
{
   if ( (time_greater (t1, t2)) || (time_equal (t1, t2)) )
      return (1);
   else
      return (0);
}
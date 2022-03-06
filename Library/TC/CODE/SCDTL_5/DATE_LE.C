/* date_le.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to determine whether a given date is less than 
   or equal to a second given date, in the sense that the first 
   date either occurs before the second date, or is the same date.
   
   INPUTS:
   1. d1, pointer to a DATE_INFO structure containing the first date.
   2. d2, pointer to a DATE_INFO structure containing the second date.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the first date
      is less than or equal to the second date.
      
      0 = the first date IS NOT less than or equal to the second.
      1 = the first date IS     less than or equal to the second.
       
   NOTES:
   1. This routine does not validate the input dates.

   2. There is order to the inputs. The routine determines whether the
      relationship "d1 <= d2" is true. Reversing the order of the inputs
      changes the returned value.
*/

#include "scdtl_1.h"
#include "scdtl_5.h"

int date_less_or_equal (struct DATE_INFO *d1, struct DATE_INFO *d2)
{
   if ( (date_less (d1, d2)) || (date_equal (d1, d2)) )
      return (1);
   else
      return (0);
}

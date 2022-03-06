/* egdttoda.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the current system date as a date in the ancient Egyptian 
   calendar system.

   INPUTS:
   1. None
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the current 
      system date, converted to a date in the ancient Egyptian calendar 
      system.

   NOTES:
   1. This routine uses the 'get_system_date' function. As the system
      is issued, the 'get_system_date ()' function is defined for DOS
      systems only. To use this routine on non-DOS systems, the function
      'get_system_date ()' must be re-defined for the local system.
*/

#include "scdtl_2.h"
#include "scdtl_3.h"
#include "egypt_2.h"

struct DATE_INFO egyptian_date_today (void)
{
   double jd;
   struct DATE_INFO d, ed;

   d = get_system_date ();
   jd = date_to_JD0 (&d);
   ed = JD0_to_egyptian_date (jd);
   
   return (ed);
}

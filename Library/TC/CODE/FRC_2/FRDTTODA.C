/* frdttoda.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the current system date as a date in the French Revolutionary
   calendar (FRC) system.

   INPUTS:
   1. None
   
   OUTPUTS:
   1. returned by routine, a DATE_INFO structure containing the current 
      system date, converted to a date in the FRC system.

   NOTES:
   1. This routine uses the 'get_system_date' function. As the system
      is issued, the 'get_system_date ()' function is defined for DOS
      systems only. To use this routine on non-DOS systems, the function
      'get_system_date ()' must be re-defined for the local system.
*/

#include "scdtl_2.h"
#include "scdtl_3.h"
#include "frc_2.h"

struct DATE_INFO frc_date_today (void)
{
   double jd;
   struct DATE_INFO d, fd;

   d = get_system_date ();
   jd = date_to_JD0 (&d);
   fd = JD0_to_frc_date (jd);
   
   return (fd);
}

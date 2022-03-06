/* mydttoda.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return the current system date as a MAYA_DATE 
   structure.
   
   INPUTS:
   1. None.
   
   OUTPUTS:
   1. returned by routine, a MAYA_DATE structure representing the current
      system date.
   
   NOTES:
   1. The conversion assumes the 'normal initial' date of '4 Ahau 8 Cumhu'.
   
*/

#include "scdtl_3.h"
#include "maya_2.h"

struct MAYA_DATE maya_date_today (void)
{
   struct MAYA_DATE md;
   struct DATE_INFO d;
   
   d = get_system_date ();
   md = date_to_maya_date (&d);
   
   return (md);
}

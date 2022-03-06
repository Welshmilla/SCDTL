/* mkhadate.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to build a HAAB_DATE structure 'haab' date from inputs. 
   Typical usage is in data entry and testing.
   
   INPUTS:
   1. d, the day index, 0 to 19.
   2. u, the uinal (month) index, 1 to 19.
   
   OUTPUTS:
   1. returned by routine, a HAAB_DATE structure which represents the date
      given by the values.
   
   NOTES:
   1. This routine does not validate the inputs.
*/

#include "maya_1.h"

struct HAAB_DATE make_haab_date (int d, int u)
{
   struct HAAB_DATE h;
   
   h.day = d;
   h.uinal = u;
   
   return (h);
}

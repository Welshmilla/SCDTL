/* mkscdate.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to build a SC_DATE from inputs. Typical usage is
   in data entry and testing.
   
   INPUTS:
   1. d, type int, the day number, 1 to 13.
   2. i, type int, the day name index, 1 to 20.
   
   OUTPUTS:
   1. returned by routine, a SC_DATE structure which represents the date
      given by the values.
   
   NOTES:
   1. This routine does not validate the inputs.
*/ 

#include "maya_1.h"

struct SC_DATE make_sc_date (int d, int i)
{
   struct SC_DATE s;
   
   s.day = d;
   s.index = i;
   
   return (s);
}

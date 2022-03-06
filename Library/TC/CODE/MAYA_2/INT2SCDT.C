/* int2scdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine for Maya calendars, to convert an integer in the range
   of 1 to 260 into a SC_DATE structure date in the Sacred Calendar (SC).
   
   INPUTS:
   1. d, type int, an integer in the range 1 to 260, assumed to represent 
      a number of days in the Sacred Calendar.
   
   OUTPUTS:
   1. returned by routine, a SC_DATE structure containing the information
      identifying the corresponding date in the SC system.
   
   NOTES:
   1. Inputs which are out-of-range are cycled to fall into the range
      of 1 to 260 by modulo 260 assignment.
   
*/

#include "maya_2.h"

struct SC_DATE int_to_sc_date (int d)
{
   int d1;
   struct SC_DATE sc;
   
   d1 = normalize_int (d, MOD_260);
   sc.day = normalize_int (d1, MOD_13);
   sc.index = normalize_int (d1, MOD_20);
   
   return (sc);            
}

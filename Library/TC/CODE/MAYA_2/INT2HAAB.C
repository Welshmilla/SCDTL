/* int2haab.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to build a HAAB_DATE structure date within the Solar 
   Year ('haab') from an integer in the range of 1 to 365, representing 
   a day number in the solar year.
   
   INPUTS:
   1. d, type int, integer in the range 1 to 365.
   
   OUTPUTS:
   1. returned by routine, a HAAB_DATE structure for the input number.
   
   NOTES:
   1. This routine corrects out-of-range inputs to the range of 1 to 365.
*/

#include "maya_2.h"

struct HAAB_DATE int_to_haab_date (int d)
{
   struct HAAB_DATE h;
   int d1;

   d1 = normalize_int (d, MOD_365);
      
   h.uinal = d1 / 20;
   h.day = d1 % 20;
   
   if (h.day == 0)
      h.day = 20;
   else
      h.uinal++;
      
   h.day--;
   
   return (h);      
}

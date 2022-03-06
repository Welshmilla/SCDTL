/* addlluns.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine adds two LONG_LUNA structures together, and returns the 
   normalized result. This is a utility routine in the area of Jewish
   calendar applications.
   
   INPUTS:
   1. luna_1, pointer to a LONG_LUNA structure, containing the information
      for a lunation.
      
   2. luna_2, pointer to a LONG_LUNA structure, containing the information
      for a lunation.   
      
   OUTPUTS:
   1. Returned by routine, a LONG_LUNA structure containing the information
      for the sum of the lunations, normalized to correct numbers of units.
      
   NOTES:
   1. This routine uses the LONG_LUNA structure, and carries results to
      the level of months.
*/

#include "jewish_2.h"

struct LONG_LUNA add_long_lunas (struct LONG_LUNA *luna_1, 
                                 struct LONG_LUNA *luna_2)
{
   double m, w, d, h, k;
   struct LONG_LUNA luna_out;

   m = (double) luna_1->months + (double) luna_2->months;
   w = (double) luna_1->weeks + (double) luna_2->weeks;
   d = (double) luna_1->days + (double) luna_2->days;
   h = (double) luna_1->hours + (double) luna_2->hours;
   k = (double) luna_1->halakim + (double) luna_2->halakim;

   luna_out = normalize_long_luna (m, w, d, h, k);
  
   return (luna_out);
}

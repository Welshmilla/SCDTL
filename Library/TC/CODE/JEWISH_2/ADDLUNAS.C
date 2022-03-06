/* addlunas.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine adds two LUNATION structures together, and returns the 
   normalized result. This is a utility routine in the area of Jewish
   calendar applications.
   
   INPUTS:
   1. luna_1, pointer to a LUNATION structure, containing the information
      for a lunation.
   2. luna_2, pointer to a LUNATION structure, containing the information
      for a lunation.   
      
   OUTPUTS:
   1. Returned by routine, a LUNATION structure containing the information
      for the sum of the lunations, normalized to correct numbers of units.
      
   NOTES:
   1. This routine uses the LUNATION structure, and carries results to
      the level of weeks only.
*/

#include "jewish_2.h"

struct LUNATION add_lunations (struct LUNATION *luna_1, 
                               struct LUNATION *luna_2)
{
   double w, d, h, k;
   struct LUNATION luna_out;

   w = (double) luna_1->weeks + (double) luna_2->weeks;
   d = (double) luna_1->days + (double) luna_2->days;
   h = (double) luna_1->hours + (double) luna_2->hours;
   k = (double) luna_1->halakim + (double) luna_2->halakim;

   luna_out = normalize_luna (w, d, h, k);
  
   return (luna_out);
}

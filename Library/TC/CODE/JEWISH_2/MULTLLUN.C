/* multllun.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine multiplies the members of a LONG_LUNA structure by an integer,
   and returns the normalized result. This is a utility routine in the 
   area of Jewish calendar applications.
   
   INPUTS:
   1. n_in, type int, the integer amount by which to multiply the given
      lunation. Valid 'n_in' >= 0.
      
   2. luna_in, pointer to a LONG_LUNA structure, containing the information
      for a lunation.   
      
   OUTPUTS:
   1. Returned by routine, a LONG_LUNA structure containing the information
      for the product of the multiplication, normalized to correct numbers 
      of units.
      
   NOTES:
   1. This routine uses the LONG_LUNA structure, and carries results to
      the level of months.
      
   2. This routine intercepts negative values of 'n_in', and sets them to
      the absolute value. No warning is issued in this case, and no other
      validation is performed.
      
   3. The normal usage of this routine is in determining the number of
      lunations which have elapsed for a given year, and accumulating
      the total number of days, for the purpose of determining the
      total number of elapsed days since the Era of Creation.
*/

#include "jewish_2.h"

struct LONG_LUNA multiply_long_luna (int n_in, struct LONG_LUNA *luna_in)
{
   int n;
   double m, w, d, h, k;
   struct LONG_LUNA luna_out;

   n = n_in;
   
   if (n < 0)
      n = -n;

   m = (double) luna_in->months * (double) n;
   w = (double) luna_in->weeks * (double) n;
   d = (double) luna_in->days * (double) n;
   h = (double) luna_in->hours * (double) n;
   k = (double) luna_in->halakim * (double) n;

   luna_out = normalize_long_luna (m, w, d, h, k);
   
   return (luna_out);
}

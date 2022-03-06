/* multluna.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine multiplies the members of a lunation structure by an integer,
   and returns the normalized result. This is a utility routine in the 
   area of Jewish calendar applications.
   
   INPUTS:
   1. n_in, type int, the integer amount by which to multiply the given
      lunation. Valid 'n_in' >= 0.
      
   2. luna_in, pointer to a LUNATION structure, containing the information
      for a lunation.   
      
   OUTPUTS:
   1. Returned by routine, a LUNATION structure containing the information
      for the product of the multiplication, normalized to correct numbers 
      of units.
      
   NOTES:
   1. This routine uses the LUNATION structure, and carries results to
      the level of weeks only.
      
   2. This routine intercepts negative values of 'n_in', and sets them to
      the absolute value. No warning is issued in this case, and no other
      validation is performed.
      
   3. The normal usage of this routine is in determining the number of
      lunations which have elapsed for a given year, and accumulating
      the total number of days, for the purpose of determining the
      Molad Tishri for a given year. The LUNATION structure carries
      information only to the 'weeks' level, since the normal usage
      of this structure implies that information above the level of the
      'days' unit is typically discarded.   
*/

#include "jewish_2.h"

struct LUNATION multiply_lunation (int n_in, struct LUNATION *luna_in)
{
   int n;
   double w, d, h, k;
   struct LUNATION luna_out;

   n = n_in;
   
   if (n < 0)
      n = -n;

   w = (double) luna_in->weeks * (double) n;
   d = (double) luna_in->days * (double) n;
   h = (double) luna_in->hours * (double) n;
   k = (double) luna_in->halakim * (double) n;

   luna_out = normalize_luna (w, d, h, k);
   
   return (luna_out);
}

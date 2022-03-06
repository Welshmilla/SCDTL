/* maydtend.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine calculates a 'terminal date' for a Maya date, given
   an assumed valid count in a CR_DATE structure, and an assumed valid 
   starting date in the COMBO_DATE structure begin date.

   INPUTS:
   1. md, pointer to the MAYA_DATE structure for which the terminal, or end,
      date is to be calculated.
   
   OUTPUTS:
   1. returned by routine, a MAYA_DATE structure which contains the
      correct end date, calculated from the initial date and elapsed day
      counts given.
   
   NOTES:
   1. This routine uses the method described in 'An Introduction to the 
      Study of the Maya Hieroglyphs', by Sylvanus Morley, pages 138-143.
*/

#include "maya_2.h"

struct MAYA_DATE maya_date_end (struct MAYA_DATE *md)
{
   long sum;
   int rem, inc, h;
   struct MAYA_DATE md1;
   
   md1 = *md;
   sum = cr_date_to_long (&(md->cnt));
   rem = normalize_cr_sum (sum);
   inc = normalize_int (rem, MOD_13);
   md1.end.sc.day = normalize_int (md->beg.sc.day + inc, MOD_13);
   inc = normalize_int (rem, MOD_20);
   md1.end.sc.index = normalize_int (md->beg.sc.index + inc, MOD_20);
   inc = normalize_int (rem, MOD_365);
   h = haab_date_to_int (&(md->beg.ha));
   h = normalize_int (h + inc, MOD_365);
   md1.end.ha = int_to_haab_date (h);
   
   return (md1);
}

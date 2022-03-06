/* mkmayadt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility to create a complete Maya date from component parts.
   
   INPUTS:
   1. beg, pointer to COMBO_DATE structure representing the initial, or
      starting date for the Maya date.
   2. cnt, pointer to the CR_DATE structure representing the number of
      elapsed days since the initial date.
   3. end, pointer to the COMBO_DATE structure representing the final
      date, which is the date calculated by adding the 'cnt' to the 'beg'.
   
   OUTPUTS:
   1. returned by the routine, a MAYA_DATE structure representing the
      complete Maya date.
   
   NOTES:
   1. This routine does not validate the inputs.
   
*/

#include "maya_1.h"

struct MAYA_DATE make_maya_date 
       (struct COMBO_DATE *beg, struct CR_DATE *cnt, struct COMBO_DATE *end)
{
   struct MAYA_DATE md;
   
   md.beg = *beg;
   md.cnt = *cnt;
   md.end = *end;
   
   return (md);
}

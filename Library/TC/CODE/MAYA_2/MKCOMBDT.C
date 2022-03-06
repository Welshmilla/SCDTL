/* mkcombdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to create a COMBO_DATE structure from constituent
   parts.
   
   INPUTS:
   1. sc, pointer to SC_DATE structure, containing the Sacred Calendar 
      (SC) date information.
   
   2. ha, pointer to HAAB_DATE structure, containing the 'haab date'
      information.
   
   OUTPUTS:
   1. returned by routine, COMBO_DATE structure, which combines the 2
      constituent parts into one combination date.
   
   NOTES:
   1. This routine does not validate the inputs.
   
*/

#include "maya_1.h"

struct COMBO_DATE make_combo_date (struct SC_DATE *sc, struct HAAB_DATE *ha)
{
   struct COMBO_DATE cd;
   
   cd.sc = *sc;
   cd.ha = *ha;
   
   return (cd);
}

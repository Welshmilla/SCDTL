/* mkcrdate.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
    
   Utility routine to build a CR_DATE structure Calendar Round date from 
   inputs. Typical usage is in data entry and testing.
   
   INPUTS:
   1. cycle, type int, the number of cycles (= 20 katuns).
   2. katun, type int, the number of katuns (= 20 tuns).
   3. tun, type int, the number of tuns     (= 18 uinals).
   4. uinal, type int, the number of uinals (= 20 kins).
   5. kin, type int, the number of kins     (= unit days).
   
   OUTPUTS:
   1. returned by routine, a CR_DATE structure which represents the date
      given by the values.
   
   NOTES:
   1. This routine does not validate the inputs.
   
*/

#include "maya_1.h"

struct CR_DATE make_cr_date 
               (int cycle, int katun, int tun, int uinal, int kin)
{
   struct CR_DATE cr;
   
   cr.cycle = cycle;
   cr.katun = katun;
   cr.tun = tun;
   cr.uinal = uinal;
   cr.kin = kin;
   
   return (cr);
}

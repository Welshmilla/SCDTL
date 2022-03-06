/* dat2mydt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to convert 'Western' dates into their equivalent Maya
   dates.
   
   INPUTS:
   1. d, pointer to a DATE_INFO structure containing the date to convert.
   
   OUTPUTS:
   1. returned by routine, a MAYA_DATE structure containing the equivalent
      Maya date for the input.
   
   NOTES:
   1. This routine assumes the 'normal initialization' of 4 Ahau 8 Cumhu.
      The routine 'date_to_maya_date_init' allows the choice of another
      initial date for conversions.

   2. The 'magic number' defined by JD_OFFSET is the difference between
      the Julian Day number and 'Day 0' of the Maya calendar. This number,
      added to the number of days represented by a CR_DATE, gives the
      equivalent Julian Day number. The value is defined in the header
      file, "maya_1.h".
   
*/

#include "scdtl_2.h"
#include "maya_2.h"

struct MAYA_DATE date_to_maya_date (struct DATE_INFO *d)
{
   double jd;
   long sum;
   struct COMBO_DATE init;
   struct MAYA_DATE md;
   struct SC_DATE ahau4;
   struct HAAB_DATE cumhu8;
   
   ahau4 = make_sc_date (4, 20);
   cumhu8 = make_haab_date (8, 18);
   init = make_combo_date (&ahau4, &cumhu8);
   
   jd = date_to_JD0 (d);
   sum = (long) jd - JD_OFFSET;
   md.cnt = long_to_cr_date (sum);
   md = make_maya_date (&init, &(md.cnt), &init);
   md = maya_date_end (&md);
   
   return (md);
}

/* jd02mydt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to convert Julian Day numbers to their corresponding
   dates in the Maya calendar system.
   
   INPUTS:
   1. jd, type double, the Julian Day number to be converted to its
      corresponding Maya date.
   
   OUTPUTS:
   1. Returned by routine, a MAYA_DATE structure containing the equivalent
      Maya date for the input.
   
   NOTES:
   1. This routine assumes the 'normal initialization' of 4 Ahau 8 Cumhu.

   2. The 'magic number' defined by JD_OFFSET is the difference between
      the Julian Day number and 'Day 0' of the Maya calendar. This number,
      added to the number of days represented by a CR_DATE, gives the
      equivalent Julian Day number. The value is defined in the header
      file, "maya_1.h".
*/

#include "maya_2.h"

struct MAYA_DATE JD0_to_maya_date (double jd)
{
   long sum;
   struct COMBO_DATE init;
   struct SC_DATE ahau4;
   struct HAAB_DATE cumhu8;
   struct MAYA_DATE md;
   
   ahau4 = make_sc_date (4, 20);
   cumhu8 = make_haab_date (8, 18);
   init = make_combo_date (&ahau4, &cumhu8);
   sum = (long) jd - JD_OFFSET;
   md.cnt = long_to_cr_date (sum);
   md = make_maya_date (&init, &(md.cnt), &init);
   md = maya_date_end (&md);
   
   return (md);
}

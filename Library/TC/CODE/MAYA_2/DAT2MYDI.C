/* dat2mydi.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to convert a 'Western' date to its equivalent date in the
   Maya calendar. This routine allows an arbitrary 'initial date' for the
   start of the Maya calendar, instead of using the 'normal initialization'
   of '4 Ahau 8 Cumhu' automatically.
   
   INPUTS:
   1. d, pointer to the 'Western' date structure to be converted.
   
   2. init, pointer to the COMBO_DATE structure containing the initial 
      date to be used in the conversion.

   OUTPUTS:
   1. output of the routine, a MAYA_DATE structure, containing the 
      equivalent date of the Western input date.
   
   NOTES:
   1. The 'magic number' defined by the JD_OFFSET is the difference 
      between the Julian Day number (JD#) and the 'Day 0' in the Maya 
      calendar. This number, added to the number of elapsed days 
      represented by a CR_DATE, gives the equivalent JD#. The value is 
      defined in the header file, "maya_1.h".
   
*/

#include "maya_2.h"
#include "scdtl_2.h"

struct MAYA_DATE date_to_maya_date_init 
                 (struct DATE_INFO *d, struct COMBO_DATE *init)
{
   double jd;
   long sum;
   struct MAYA_DATE md;
   
   jd = date_to_JD0 (d);
   sum = (long) jd - JD_OFFSET;
   md.cnt = long_to_cr_date (sum);
   md = make_maya_date (init, &(md.cnt), init);
   md = maya_date_end (&md);
   
   return (md);
}

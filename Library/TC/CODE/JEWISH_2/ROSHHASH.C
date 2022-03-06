/* roshhash.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number of Rosh Hashanah for a given
   year in the Jewish calendar system.

   INPUTS:
   1. am, type int, the year 'Anno Mundi' in the Jewish calendar system.
      Valid values are 'am' > 0.
   
   OUTPUTS:
   1. Returned by routine, type long, the total count of unit days which
      corresponds to the date of Rosh Hashanah for the given year, counting
      from -4712 JAN 01, the start of the Julian Day system. This count is, 
      in effect, the Julian Day number for Rosh Hashanah (the Jewish new 
      year) for the given year, and thus, the starting point for any 
      additional calculations for that year.
      
   NOTES:
   1. The routine intercepts values of 'am' less than '0', and uses the
      absolute value. No warning is issued in this case.
      
   2. The routine intercepts values of 'am' less than 1, and sets them 
      to '1', as the smallest valid value. No warning is issued in this 
      case, and no other validation is performed.
*/

#include "jewish_2.h"

long rosh_hashanah (int am)
{
   int yr;
   long day_count;
   struct LONG_LUNA ltm, lrh;

   yr = am;
   
   if (yr < 0)
      yr = -yr;
      
   if (yr < 1)
      yr = 1;   

   ltm = molad_tishri_long (yr);
   lrh = postponement_long (yr, &ltm);
   day_count = long_luna_to_long_days (&lrh);   
   
   return (day_count);
}

/* llun2lng.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine sums the days, weeks and months in a LONG_LUNA structure 
   into a total of days, then adds the offset in the Julian Day series 
   for the date -3760 OCT 07, which is 'Anno Mundi 1 Tishri 1'.

   This routine returns the Julian Day number for a date expressed 
   in lunations using the LONG_LUNA structure.
   
   INPUTS:
   1. luna, pointer to a LONG_LUNA structure, containing the date
      in the Jewish calendar for which the total day count is desired.
   
   OUTPUTS:
   1. Returned by routine, type long, the count in days from the
      Era of Creation to the given input date.
   
   NOTES:
   1. The epochal molad is 2 days, 5 hours, 204 halakim. This quantity
      is used in the 'molad_tishri ()' routine to initialize the Molad
      Tishri calculations, and ensure that the proper day of the week
      results. For the purposes of calculating elapsed days, however,
      this initial molad already includes two days from the beginning
      of the count. Since calendrical applications for the Jewish calendar
      normally start by determining the Molad Tishri for the year, the
      epochal molad will normally appear as part of the input.
      
      Therefore, the 'magic number' of 347996 is derived as:
      
      1. The Julian Day number of Monday -3760 OCT 07, which is 347998.
      
      2. Less the two days already included in the initial epochal molad,
         in the 'molad_tishri ()' routine, or other routine which calculates
         a lunation.
*/

#include "jewish_2.h"

long long_luna_to_long_days (struct LONG_LUNA *luna)
{
   long total;
   
   total = luna->days;
   total += (luna->weeks) * 7L;
   total += (luna->months) * 28L;
   total += 347996L;

   return (total);
}

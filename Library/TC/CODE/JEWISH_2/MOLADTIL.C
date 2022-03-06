/* moladtil.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   Routine returns the Molad Tishri for a given year in the Jewish
   calendar. This routine is similar to the 'molad_tishri ()' routine,
   but returns a LONG_LUNA structure.
   
   INPUTS:
   1. am, type int, the year 'Anno Mundi' in the Jewish calendar system.
      Valid values are 'am' > 0.
   
   OUTPUTS:
   1. Returned by routine, a LONG_LUNA structure containing the Molad 
      Tishri for the given year. 
   
   NOTES:
   1. This routine intercepts negative values for 'am', and uses the
      absolute value. No warning is issued in this case.
      
   2. This routine intercepts the value of '0' for 'am', and sets it
      to the value of '1', as the smallest valid value. No warning
      is issued in this case, and no other validation is performed.
      
   3. Determination of the Molad Tishri is the first of the three
      critical steps in determining the structure of a Jewish calendar
      year. The new year is required to fall on the molad of the first
      month, Tishri. The day may be postponed by certain rules, however,
      in the second step.
*/

#include "jewish_2.h"

struct LONG_LUNA molad_tishri_long (int am)
{
   int yr, elapsed_years, r19, n19, n13, n12;
   int total_common_years [19] = {0, 1, 2, 2, 3, 4, 4, 5, 5, 6, 
                                  7, 7, 8, 9, 9, 10, 11, 11, 12};
   int total_leap_years [19] = {0, 0, 0, 1, 1, 1, 2, 2, 3, 3, 
                                3, 4, 4, 4, 5, 5, 5, 6, 6};
                                 
   struct LONG_LUNA t_molad, temp_luna, luna_12, luna_13, luna_235;
   
   yr = am;
   
   if (yr < 0)
      yr = -yr;
      
   if (yr == 0)
      yr = 1;
         
   elapsed_years = (yr - 1);
   r19 = elapsed_years % 19;
   n19 = elapsed_years / 19;
   n13 = total_leap_years [r19];
   n12 = total_common_years [r19];
   
   t_molad = make_long_luna (0L, 0L, 2L, 5L, 204L);
   luna_12 = make_long_luna (0L, 50L, 4L, 8L, 876L);
   luna_13 = make_long_luna (0L, 54L, 5L, 21L, 589L);
   luna_235 = make_long_luna (247L, 3L, 2L, 16L, 595L);
   
   temp_luna = multiply_long_luna (n12, &luna_12);
   t_molad = add_long_lunas (&t_molad, &temp_luna);
   
   temp_luna = multiply_long_luna (n13, &luna_13);
   t_molad = add_long_lunas (&t_molad, &temp_luna);
   
   temp_luna = multiply_long_luna (n19, &luna_235);
   t_molad = add_long_lunas (&t_molad, &temp_luna);
   
   return (t_molad);
}

/* molad_ti.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   INPUTS:
   1. am, type int, the year 'Anno Mundi' in the Jewish calendar system.
      Valid values are 'am' > 0.
   
   OUTPUTS:
   1. Returned by routine, a LUNATION structure containing the Molad 
      Tishri for the given year. The important part of this structure
      for most purposes is the 'days' units, which indicates the day
      of the week when the conjunction (new moon) or 'molad' occurs
      for the new year. 
   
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

struct LUNATION molad_tishri (int am)
{
   int yr, elapsed_years, r19, n19, n13, n12;
   int total_common_years [19] = {0, 1, 2, 2, 3, 4, 4, 5, 5, 6, 
                                  7, 7, 8, 9, 9, 10, 11, 11, 12};
   int total_leap_years [19] = {0, 0, 0, 1, 1, 1, 2, 2, 3, 3, 
                                3, 4, 4, 4, 5, 5, 5, 6, 6};
                                 
   struct LUNATION t_molad, temp_luna, luna_12, luna_13, luna_235;
   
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
   
   t_molad = make_lunation (0, 2, 5, 204);
   luna_12 = make_lunation (0, 4, 8, 876);
   luna_13 = make_lunation (0, 5, 21, 589);
   luna_235 = make_lunation (0, 2, 16, 595);
   
   temp_luna = multiply_lunation (n12, &luna_12);
   zero_weeks (&temp_luna);
   t_molad = add_lunations (&t_molad, &temp_luna);
   
   temp_luna = multiply_lunation (n13, &luna_13);
   zero_weeks (&temp_luna);
   t_molad = add_lunations (&t_molad, &temp_luna);
   
   temp_luna = multiply_lunation (n19, &luna_235);
   zero_weeks (&temp_luna);
   t_molad = add_lunations (&t_molad, &temp_luna);
   
   zero_weeks (&t_molad);
   
   return (t_molad);
}

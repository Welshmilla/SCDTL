/* frdedanm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the names of the ten days of a 'Decade' ('week') in the French 
   Revolutionary calendar. The day name is given in ASCII characters.
   
   Information is taken from 'French Revolutionary Calendar', New York
   Zoetrope, 1982, ISBN 0-918432-43-X.
   
   INPUTS:
   1. day_index, type int, representing the day in the Decade, as:
   
     Index  Day Name
     -----  --------
      1     Primedi
      2     Duodi
      3     Tridi
      4     Quartidi
      5     Quintidi
      6     Sextidi
      7     Septidi
      8     Octidi
      9     Nonidi
     10     Decadi
   
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the day
      number.
      
   NOTES:
   1. Returns NULL for days outside the 1 - 10 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 9 characters 
      in length, including the terminating null.

   3. The 'Decade' is the general equivalent of a 'week' unit. Each month
      of the FRC was divided into 3 'Decades' of 10 days, much like the
      'decans' of the Egyptian calendar. The tenth day of the decade was
      considered a day of rest.
*/

#include <stdio.h>

char *frc_decade_day_name (int day_index)
{
   char *day_table [10] = {"Primedi", "Duodi", "Tridi", "Quartidi", 
                           "Quintidi", "Sextidi", "Septidi", "Octidi", 
                           "Nonidi", "Decadi"};

   if ( (day_index < 1) || (day_index > 10) )
      return (NULL);

   return (day_table [day_index - 1]);
}

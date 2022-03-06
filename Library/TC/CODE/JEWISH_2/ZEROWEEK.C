/* zeroweek.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine in the Jewish calendar system to set the 'weeks'
   units in a LUNATION structure to zero. 
   
   INPUTS:
   1. luna, pointer to a LUNATION structure, containing the lunation
      information which requires correction.
      
   OUTPUTS:
   1. None. The routine zeroes the 'weeks' units in the structure
      pointed to by 'luna'.
      
   NOTES:
   1. This is a utility routine, used by other routines in the Jewish
      calendar system function set.
    
   2. This routine sets the highest unit ('weeks') to zero.
   
   3. The normal usage of this routine is to zero out the weeks units
      in situations where its value is not of interest, such as in
      calculating the Molad Tishri, or the shift in days for Rosh Hashanah,
      where the units of weeks are irrelevant.
*/

#include "jewish_1.h"

void zero_weeks (struct LUNATION *luna)
{
   luna->weeks = 0;
   
   return;
}

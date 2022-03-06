/* haab2int.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return the day number represented by a given
   date within the Solar Year of 365 days. Days are indexed from 0 to 19,
   and uinals ('months') are indexed from 1 to 19. The last uinal contains
   only 5 days, the others contain 20, to make (18 * 20) + 5 = 365 days.
   
   INPUTS:
   1. h, pointer to HAAB_DATE structure containing the haab date.
   
   OUTPUTS:
   1. returned by routine, type int, representing the day number.
   
   NOTES:
   1. The routine does not validate the input.
*/

#include "maya_1.h"

int haab_date_to_int (struct HAAB_DATE *h)
{
   return ((h->uinal - 1) * 20 + (h->day + 1));
}

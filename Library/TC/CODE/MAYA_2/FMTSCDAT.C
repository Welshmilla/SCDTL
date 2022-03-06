/* fmtscdat.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
      
   Utility routine to format a SC_DATE structure Sacred Calendar date 
   for display.
   
   INPUTS:
   1. sc, pointer to SC_DATE structure containing the SC date to display.
   
   OUTPUTS:
   1. s, string, containing the output.
   
   NOTES:
   1. The length of the outputs is variable.
   
   2. The output area designated to receive the string needs to be
      sized to hold the maximum possible output length of 12 characters,
      including the terminating null.
*/

#include <stdio.h>
#include "maya_2.h"

void format_sc_date (struct SC_DATE *sc, char *s)
{
   char buff [9];
   
   sc_day_name (sc->index, buff);
   sprintf (s, "%2d %-8s", sc->day, buff);
   
   return;
}

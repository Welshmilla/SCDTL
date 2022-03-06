/* fmthadat.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
      
   Utility routine to format a  HAAB_DATE structure 'haab' Solar Year 
   date for display.
   
   INPUTS:
   1. h, pointer to HAAB_DATE structure containing the haab date to display.
   
   OUTPUTS:
   1. s, string, containing the output.
   
   NOTES:
   1. The length of the outputs is variable.
      
   2. The output area designated to receive the string needs to be
      sized to hold the maximum possible output length of 10 characters,
      including the terminating null.
*/

#include <stdio.h>
#include "maya_2.h"

void format_haab_date (struct HAAB_DATE *h, char *s)
{
   char buff [7];
   
   uinal_name (h->uinal, buff);
   sprintf (s, "%2d %-6s", h->day, buff);
   
   return;
}

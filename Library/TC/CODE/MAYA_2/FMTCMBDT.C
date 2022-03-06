/* fmtcmbdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to format a COMBO_DATE structure date for display.

   INPUTS:
   1. cd, pointer to COMBO_DATE structure representing the date to display.
   
   OUTPUTS:
   1. s, string, containing the formatted result. 
   
   NOTES:
   1. The output area allotted for the string needs to be sized to accomodate
      the largest possible size, which is 22 characters, including the 
      terminating null.
*/

#include <stdio.h>
#include "maya_2.h"

void format_combo_date (struct COMBO_DATE *cd, char *s)
{
   char sc_buff [12];
   char ha_buff [10];
   
   format_sc_date (&(cd->sc), sc_buff);
   format_haab_date (&(cd->ha), ha_buff);
   sprintf (s, "%s %s", sc_buff, ha_buff);
   
   return;
}

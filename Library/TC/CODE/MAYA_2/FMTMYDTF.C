/* fmtmydtf.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to format a MAYA_DATE structure for display, using
   the 'full' format, which displays the initial date, in addition
   to the CR date and terminal date.
   
   INPUTS:
   1. md, pointer to the MAYA_DATE structure which contains the date to be
      formatted for display.
   
   OUTPUTS:
   1. s, string, containing the result.
   
   NOTES:
   1. The area allotted for the output string needs to be sized to hold
      the maximum possible size, which is 59 characters, including the 
      terminating null.
*/

#include <stdio.h>
#include "maya_2.h"

void format_maya_date_full (struct MAYA_DATE *md, char *s)
{
   char cd_buff1 [22];
   char cr_buff [15];
   char cd_buff2 [22];
   
   format_combo_date (&(md->beg), cd_buff1);
   format_cr_date (&(md->cnt), cr_buff);
   format_combo_date (&(md->end), cd_buff2);
   sprintf (s, "%s %s %s", cd_buff1, cr_buff, cd_buff2);
   
   return;   
}

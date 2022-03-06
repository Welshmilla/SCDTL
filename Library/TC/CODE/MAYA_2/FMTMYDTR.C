/* fmtmydtr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to format a MAYA_DATE for display. This routine produces
   a 'regular' date format, as opposed to a 'full' format. The regular
   format consists of CR date and terminal date, leaving the initial date
   undisplayed. The initial date is almost always the same one in virtually
   all known cases, so its inclusion is generally considered redundant, and 
   it is normally skipped.
   
   INPUTS:
   1. md, pointer to the MAYA_DATE structure containing the date to be
      formatted.
   
   OUTPUTS:
   1. s, string, containing the output.
   
   NOTES:
   1. The area allotted for output needs to be sized to contain the largest
      possible size, which is 37 characters, including the terminating null.
*/ 

#include <stdio.h>
#include "maya_2.h"

void format_maya_date_regular (struct MAYA_DATE *md, char *s)
{
   char cd_buff [22];
   char cr_buff [15];
   
   format_cr_date (&(md->cnt), cr_buff);
   format_combo_date (&(md->end), cd_buff);
   sprintf (s, "%s %s", cr_buff, cd_buff);
   
   return;   
}

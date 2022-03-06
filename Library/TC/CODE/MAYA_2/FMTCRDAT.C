/* fmtcrdat.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
      
   Utility routine to format a CR_DATE structure Calendar Round date 
   for display.
   
   INPUTS:
   1. c, pointer to CR_DATE structure, containing the CR date to display.
   
   OUTPUTS:
   1. s, string, containing the output.
   
   NOTES:
   1. The length of the outputs is constant, at 15 characters, including
      the terminating null.
      
   2. The output area designated to receive the string needs to be
      sized to hold the output length of 15 characters.
      
   3. The convention of left-to-right display, starting with 'cycles', 
      and using the dot separator, is followed here.      
*/

#include <stdio.h>
#include "maya_1.h"

void format_cr_date (struct CR_DATE *cr, char *s)
{
   sprintf (s, "%02d.%02d.%02d.%02d.%02d", 
            cr->cycle, cr->katun, cr->tun, cr->uinal, cr->kin);
   
   return;
}

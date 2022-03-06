/* setsdate.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Sets the system date using DOS interrupt 0x21, function 0x2B (Set date). 
   The date must fall between 01 JAN 1980 and 31 DEC 2099.

   INPUTS:
   1. d, pointer to DATE_INFO, the date.

   OUTPUTS:
   1. Returned by routine, type int, an integer indicating function 
      success:
   
      0x00 = date set successfully.
      0xFF = date invalid (ignored).
      
   NOTES:
   1. The routine does not validate the input date.
   
   2. This routine is valid for DOS systems only.
*/

#include <dos.h>
#include "scdtl_1.h"

int set_system_date (struct DATE_INFO *d)
{
   int year, month, day;
   union REGS regs;

   year = d->year;
   month = d->month;
   day = d->day;
   
   regs.h.ah = 0x2B;
   regs.h.dl = day;
   regs.h.dh = month;
   regs.x.cx = year;
   intdos (&regs, &regs);
   
   return (regs.h.al);
}

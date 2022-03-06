/* getsdate.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Obtains the DOS system date, using DOS interrupt 0x21, function 0x2A 
   (Get date).   

   INPUTS:
   1. None
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the current 
      system date.

   NOTES:
   1. This function is defined for DOS systems only. It is NOT portable 
      to non-DOS systems, in general.    
*/

#include <dos.h>
#include "scdtl_1.h"

struct DATE_INFO get_system_date (void)
{
   struct DATE_INFO d;
   union REGS regs;

   regs.h.ah = 0x2A;
   intdos (&regs, &regs);
   
   d.day = regs.h.dl;
   d.month = regs.h.dh;
   d.year = regs.x.cx;
   
   return (d);
}

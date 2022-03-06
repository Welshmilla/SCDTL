/* getstime.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Obtains the DOS system time, using interrupt 0x21, function 0x2C. 
   The function assumes a 24-hour clock. 

   INPUTS:
   1. None
   
   OUTPUTS:
   1. return value, TIME_INFO structure, representing the time.
   
   NOTES:
   1. This function does not return hundredths of seconds, which is 
      generally discontinuous on PC compatibles, because the real-time 
      clock does not have accuracy to single hundredths of seconds.
      
   2. This routine is defined for DOS systems only.   
*/

#include <dos.h>
#include "scdtl_1.h"

struct TIME_INFO get_system_time (void)
{
   struct TIME_INFO t;
   union REGS regs;

   regs.h.ah = 0x2C;
   intdos (&regs, &regs);

   t.hours = regs.h.ch;
   t.minutes = regs.h.cl;
   t.seconds = regs.h.dh;
   
   return t;
}

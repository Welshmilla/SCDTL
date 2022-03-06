/* getstime.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Obtains the system time.
   The function assumes a 24-hour clock. 

   INPUTS:
   1. None

   OUTPUTS:
   1. Returned by routine, a TIME_INFO structure containing the current
      system time.
   
   NOTES:
   1. This function does not return hundredths of seconds, which is 
      generally discontinuous on PC compatibles, because the real-time 
      clock does not have accuracy to single hundredths of seconds.
*/

#include "scdtl_1.h"

#if defined (_WIN32)
#include <windows.h>

struct TIME_INFO get_system_time (void)
{
   SYSTEMTIME st;
   struct TIME_INFO t;

   GetLocalTime (&st);

   t.hours = st.wHour;
   t.minutes = st.wMinute;
   t.seconds = st.wSecond;

   return t;
}
#elif defined (_MSDOS)
#include <dos.h>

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
#endif

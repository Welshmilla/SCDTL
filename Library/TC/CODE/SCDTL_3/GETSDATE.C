/* getsdate.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Obtains the system date.

   INPUTS:
   1. None
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the current 
      system date.
*/

#include "scdtl_1.h"

#if defined (_WIN32)
#include <windows.h>

struct DATE_INFO get_system_date (void)
{
   SYSTEMTIME st;
   struct DATE_INFO d;

   GetLocalTime (&st);

   d.month = st.wMonth;
   d.day = st.wDay;
   d.year = st.wYear;

   return d;
}
#elif defined (_MSDOS)
#include <dos.h>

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
#endif

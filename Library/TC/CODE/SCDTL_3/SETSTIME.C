/* setstime.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Sets the system time.
   The time assumes the use of a 24-hour clock.

   INPUTS:
   1. t, pointer to a TIME_INFO structure containing the time.

   OUTPUTS:
   1. Returned by routine, type int, an integer indicating function 
      success:
   
      0x00 = time set successfully.
      0xFF = time invalid (ignored).
   
   NOTES:
   1. This routine sets hundredths of a second to 0, therefore accuracy 
      is to one second. 
      
   2. This routine does not validate the input.
*/

#include "scdtl_1.h"

#if defined (_WIN32)
#include <windows.h>

int set_system_time (struct TIME_INFO *t)
{
   SYSTEMTIME st;
   BOOL fTimeSet;
   int iRet;

   GetLocalTime (&st);

   st.wHour = t->hours;
   st.wMinute = t->minutes;
   st.wSecond = t->seconds;

   fTimeSet = SetLocalTime (&st);

   if (fTimeSet = TRUE)
      iRet = 0;
   else
      iRet = 0xff;

   return iRet;
}
#elif defined (_MSDOS)
#include <dos.h>

int set_system_time (struct TIME_INFO *t)
{
   int hours, minutes, seconds;
   union REGS regs;
   
   hours = t->hours;
   minutes = t->minutes;
   seconds = t->seconds;

   regs.h.ah = 0x2D;
   regs.h.ch = hours;
   regs.h.cl = minutes;
   regs.h.dh = seconds;
   regs.h.dl = 0;    
   intdos (&regs, &regs);
   
   return (regs.h.al);
}
#endif

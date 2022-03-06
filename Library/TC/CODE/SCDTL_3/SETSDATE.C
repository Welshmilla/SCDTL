/* setsdate.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Sets the system date.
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
*/

#include "scdtl_1.h"

#if defined (_WIN32)
#include <windows.h>

int set_system_date (struct DATE_INFO *d)
{
   SYSTEMTIME st;
   BOOL fTimeSet;
   int iRet;

   GetLocalTime (&st);

   st.wMonth = d->month;
   st.wDay = d->day;
   st.wYear = d->year;

   fTimeSet = SetLocalTime (&st);

   if (fTimeSet = TRUE)
      iRet = 0;
   else
      iRet = 0xff;

   return iRet;
}
#elif defined (_MSDOS)
#include <dos.h>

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
#endif

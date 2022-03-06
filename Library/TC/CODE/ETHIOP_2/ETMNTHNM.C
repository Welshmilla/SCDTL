/* etmnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the name of the month in the Ethiopian calendar.
   
   INPUTS:
   1. month, type int, the index for the month. There are 12 months,
      and an epagomenal period of 5 or 6 days at the end of the year,
      which is considered a 13th 'month', for the purposes of identification
      of months here.
      
   OUTPUTS:
   1. Returned by routine, string, the name of the month identified by the
      month index.
      
   NOTES:
   1. The area assigned to receive the output of this routine should be
      large enough to hold the largest string, which is 10 characters,
      including the terminating null.
      
   2. The month names are those given by Frank Parise, in his work,
      'The Book of Calendars', page 127. The epagomenal period is called 
      'Pagnem' or 'Quaggimi' by the Ethiopians. The leap year is given
      the name 'Kadis Yojannis'.
      
   3. The routine returns NULL for invalid month indices (outside the
      range of 1 to 13).   
*/

#include <stdio.h>

char *ethiopian_month_name (int month)
{
   char *tab [13] = {"Maskarram", "Tekemt", "Hadar", "Tahsas", "Tarr",
                     "Yekatit", "Magawit", "Miaziah", "Genbot", "Sanni",
                     "Hamle", "Nas'hi", "Pagnem"};
                     
   if ((month < 1) || (month > 13))
      return (NULL);
      
   return (tab [month - 1]);   
}

/* dostm2tm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a time formatted as an unsigned integer using the DOS disk 
   format into a TIME_INFO time. The date assumes the use of a 24-hour
   clock.
   
   INPUTS:
   1. t, type unsigned int, representing the compressed time.
   
   OUTPUTS:
   1. Returned by routine, a TIME_INFO structure containing the time.
   
   NOTES:
   1. The input time is formatted as follows:
   
      1. Bits 0x00 - 0x04 = seconds (5 bits, values 0 - 31, only 0-29 used)
      2. Bits 0x05 - 0x0A = minutes (6 bits, values 0 - 63, only 0-59 used)
      3. Bits 0x0B - 0x0F = hours   (5 bits, values 0 - 31, only 0-23 used)
      
   2. Note that the input seconds are actually 2-second increments, since
      only 5 bits are allowed for their representation. Thus, only even
      seconds are represented, and the accuracy of the format is to 2-second
      increments only.
      
   3. This function is normally restricted to use on DOS systems. It may be
      used with any non-DOS system which uses the same time format.
*/

#include "scdtl_1.h"

struct TIME_INFO DOS_time_to_time (unsigned int t)
{
   struct TIME_INFO tm;
   
   tm.seconds = (t & 0x1F) * 2;
   tm.minutes = (t & 0x7E0) >> 0x05;
   tm.hours = (t & 0xF800) >> 0x0B;
   
   return (tm);
}

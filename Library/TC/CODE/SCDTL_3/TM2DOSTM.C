/* tm2dostm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a TIME_INFO format time to DOS disk format time. This packs
   the time into an unsigned integer.
   
   INPUTS:
   1. time, pointer to a TIME_INFO structure containing the time.
   
   OUTPUTS:
   1. Returned by routine, type unsigned int, representing the input 
      time in compressed format.
   
   NOTES:
   1. The function output is formatted as follows:
   
      1. Bits 0x00 - 0x04 = seconds (5 bits, values 0 - 31, only 0-29 used)
      2. Bits 0x05 - 0x0A = minutes (6 bits, values 0 - 63, only 0-59 used)
      3. Bits 0x0B - 0x0F = hours   (5 bits, values 0 - 31, only 0-23 used)
      
   2. Note that output seconds are actually 2-second increments, since only 
      5 bits are used to represent them, so accuracy is no greater than 2 
      seconds, and only even values for seconds will be represented. Values
      converted back to TIME_INFO format (via function 'dos_time_to_time ()',
      or other means) will not necessarily be exactly as input.
      
   3. This function is normally restricted to use on DOS systems. It may be
      used with any non-DOS system which uses the same time format.   
*/

#include "scdtl_1.h"

unsigned int time_to_DOS_time (struct TIME_INFO *time)
{
   int seconds, minutes, hours;
   unsigned int dos_tm;

   hours = time->hours;
   minutes = time->minutes;
   seconds = time->seconds;

   seconds >>= 1;
   minutes <<= 0x05;
   hours <<= 0x0B;
   dos_tm = seconds;
   dos_tm += minutes;
   dos_tm += hours;
   
   return (dos_tm);
}

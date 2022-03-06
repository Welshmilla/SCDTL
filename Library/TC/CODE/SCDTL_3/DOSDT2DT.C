/* dosdt2dt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts an unsigned integer, representing a date in the DOS disk format,
   into a DATE_INFO format date. This function is valid only for DOS file
   dates, in the range of 01 JAN 1980 to 31 DEC 2099.
   
   INPUTS:
   1. d, type unsigned int, representing the date in compressed DOS format.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date.
   
   NOTES:
   1. The format of the input date is as follows:
   
      1. Bits 0x00 - 0x04 = day   (5 bits, values 0 -  31, only 1 -  31 used).
      2. Bits 0x05 - 0x08 = month (4 bits, values 0 -  15, only 1 -  12 used). 
      3. Bits 0x09 - 0x0F = year  (7 bits, values 0 - 127, only 0 - 119 used).
   
   2. The year is relative to 1980 (i.e., year 0 is 1980).
   
   3. The function does not validate the input.
   
   4. This function is normally defined for DOS systems, only. It may be 
      used for dates which are defined in the same format on non-DOS systems.
*/

#include "scdtl_1.h"

struct DATE_INFO DOS_date_to_date (unsigned int d)
{
   struct DATE_INFO date;
   
   date.day = d & 0x1F;
   date.month = (d & 0x1E0) >> 0x05;
   date.year = (d & 0xFE00) >> 0x09;
   date.year += 1980;                   
   
   return (date);
}

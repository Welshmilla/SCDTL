/* dt2dosdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a DATE_INFO date into an unsigned integer using the DOS disk 
   format for dates, which is a compact way to represent dates between 
   01 JAN 1980 and 31 DEC 2099. 

   INPUTS:
   1. date, pointer to a DATE_INFO structure containing the date.
   
   OUTPUTS:
   1. Returned by routine, type unsigned int, the converted date in
      DOS disk file format.
   
   NOTES:
   1. Format of the output is as follows:
   
     1. Bits 0x00 - 0x04 = day   (5 bits, values 0 -  31, only 1 -  31 used).
     2. Bits 0x05 - 0x08 = month (4 bits, values 0 -  15, only 1 -  12 used).
     3. Bits 0x09 - 0x0F = year  (7 bits, values 0 - 127, only 0 - 119 used).
   
   2. The year is formed relative to 1980 (i.e., 1980 is year 0). 
   
   3. The DATE_INFO year is assumed to be a 4-digit year, but this function
   will also process 2-digit years, since the output would be invalid
   for years prior to 100 A.D.
   
   4. This function does not validate the input date.
   
   5. This function normally is defined for DOS systems, only. It may be 
      used with non-DOS systems which use the same format for dates.
*/

#include "scdtl_1.h"

unsigned int date_to_DOS_date (struct DATE_INFO *date)
{
   int day, month, year;
   unsigned int dos_dt;
   
   year = date->year;
   month = date->month;
   day = date->day;
   
   if (year < 100)              
      year += 1900;
      
   year -= 1980;
   month <<= 0x05;      
   year <<= 0x09;
   dos_dt = day;
   dos_dt += month;
   dos_dt += year;
   
   return (dos_dt);
}

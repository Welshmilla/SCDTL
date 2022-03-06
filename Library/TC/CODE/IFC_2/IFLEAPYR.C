/* ifleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns an indicator for a leap year in the International Fixed 
   Calendar (IFC) system.
   
   INPUTS:
   1. year, type int, the year, in the IFC system. Valid values are 
      integers in the range 1583 to 32767.
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the year is a
      leap year in the IFC Calendar system, as follows:
      
      0, year IS NOT a leap year in the IFC system
      1, year IS     a leap year in the IFC system
   
   NOTES:
   1. The IFC uses the Gregorian leap year rule.
      
   2. In this implementation, the IFC is assumed to be a replacement 
      for the Gregorian calendar. Therefore, years prior to A.D. 1583
      are considered to be invalid. This routine returns '0' for years 
      less than 1583. No other validation is performed, and no warning
      is issued in this case.   
*/

#include "scdtl_2.h"

int ifc_leap_year (int year)
{
   if (year < 1583)
      return (0);
      
   if (gregorian_leap_year (year))
      return (1);
   else
      return (0);      
}

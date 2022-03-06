/* mydt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to convert a MAYA_DATE to its equivalent Julian Day
   number.
   
   INPUTS:
   1. md, pointer to a MAYA_DATE structure, containing the date to 
      convert to the corresponding Julian Day number.
   
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number corresponding
      to the Maya date input.
   
   NOTES:
   1. The 'magic number' defined by JD_OFFSET is the difference between
      the Julian Day number and the 'Day 0' in the Maya calendar. This 
      number, added to the number of days represented by a CR_DATE,
      gives the equivalent Julian Day number. The value is defined in
      the header file, "maya_1.h".
   
*/

#include "maya_2.h"

double maya_date_to_JD0 (struct MAYA_DATE *md)
{
   double jd;
   long sum;
   
   sum = cr_date_to_long (&(md->cnt)) + JD_OFFSET;
   jd = (double) sum;
   
   return (jd);
}

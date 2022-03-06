/* mydt2dat.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to convert a MAYA_DATE to the equivalent date in
   the Western (Julian or Gregorian) calendar system.
   
   INPUTS:
   1. md, pointer to a MAYA_DATE structure, containing the date to 
      convert to the corresponding Western calendar date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the 
      Western calendar date corresponding to the Maya date input.
   
   NOTES:
   1. The 'magic number' defined by JD_OFFSET is the difference between
      the Julian Day number and the 'Day 0' in the Maya calendar. This 
      number, added to the number of days represented by a CR_DATE,
      gives the equivalent Julian Day number. The value is defined in
      the header file, "maya_1.h".
   
*/

#include "scdtl_2.h"
#include "maya_2.h"

struct DATE_INFO maya_date_to_date (struct MAYA_DATE *md)
{
   double jd;
   long sum;
   struct DATE_INFO date;
   
   sum = cr_date_to_long (&(md->cnt)) + JD_OFFSET;
   jd = (double) sum;
   date = JD0_to_date (jd);
   
   return (date);
}

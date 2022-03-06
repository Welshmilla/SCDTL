/* jd02badt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Converts a Julian Day number to its corresponding date in the Baha'i
   faith calendar system. 

   INPUTS:
   1. jd, type double, the Julian Day number for which the corresponding 
      Baha'i calendar date is desired.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, which contains the 
      date in the Baha'i faith calendar corresponding to the Julian Day 
      number input.
      
   NOTES:
   1. This routine uses the 'gregorian_date_to_bahai_date ()' routine
      as an intermediate step in the conversion process.
      
   2. The routine returns a date of {0, 0, 0} if the Baha'i date which
      results from the conversion of the Gregorian date is not a valid 
      Baha'i date. Therefore, Gregorian dates converting to Baha'i calendar 
      dates prior to the Baha'i epoch of 21 March 1844 (JD# 2394647) are 
      flagged as invalid, as are invalid Gregorian dates.
*/

#include "scdtl_2.h"
#include "bahai_2.h"

struct DATE_INFO JD0_to_bahai_date (double jd0)
{
   long jdl;
   struct DATE_INFO date, date2;

   date.year = 0;
   date.month = 0;
   date.day = 0;

   jdl = (long) jd0;
   
   if (jdl < 2394647L)
      return (date);
         
   date2 = JD0_to_date (jd0);
   
   if (!valid_date_gregorian (&date2))
      return (date);
   
   date = gregorian_date_to_bahai_date (&date2);
   
   return (date);
}

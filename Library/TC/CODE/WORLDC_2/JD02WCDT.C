/* jd02wcdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to its corresponding The World 
   Calendar (WC) date.
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to a The World 
      Calendar date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing The 
      World Calendar date desired.
   
   NOTES:
   1. This routine does not validate the inputs. 

   2. This routine assumes The World Calendar, which consists of 12 months
      of 4 equal quarters of 91 days, with the first month of each quarter
      receiving 31 days, and the other two months receiving 30. A 365th 
      epagomenal day, called 'Day Y' is added to all years. The WC treats
      this day as separate from all months, but it is treated here as the
      31st day of the 12th month. In leap years, an intercalary day, called
      'Day L' is inserted between the 6th and 7th months. This day is 
      treated here as the 31st day of the 6th month.
      
   3. The WC is considered here to be a replacement for the Gregorian 
      calendar, so the conversion is performed via a proleptic Gregorian
      calendar.
*/

#include "scdtl_6.h"
#include "worldc_2.h"

struct DATE_INFO JD0_to_wc_date (double jd)
{
   struct DATE_INFO date1, date2;
 
   date1 = JD0_to_gregorian_proleptic (jd);
   date2 = gregorian_proleptic_to_wc_date (&date1);

   return (date2);
}

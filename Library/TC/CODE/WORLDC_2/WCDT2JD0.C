/* wcdt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number corresponding to a given
   date in The World Calendar (WC).
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      for which the corresponding Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number for the
      input date.
      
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

double wc_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   struct DATE_INFO date1;

   date1 = wc_date_to_gregorian_proleptic (date);
   jd = gregorian_proleptic_to_JD0 (&date1);
   
   return (jd);
}

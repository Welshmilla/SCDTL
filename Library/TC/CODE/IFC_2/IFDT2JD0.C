/* ifdt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number corresponding to a given
   date in the International Fixed Calendar (IFC).
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date
      for which the corresponding Julian Day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number for the
      input date.
      
   NOTES:
   1. This routine does not validate the inputs. 

   2. This routine assumes the IFC, which consists of 13 months of 28 days.
      A 365th epagomenal day, called 'Skip Day' is added to all years. The 
      IFC treats this day as separate from all months, but it is treated 
      here as the 29th day of the 13th month. In leap years, an intercalary 
      day, called 'Leap Day' is inserted between the 6th and 7th months. 
      This day is treated here as the 29th day of the 6th month.
      
   3. The IFC is considered here to be a replacement for the Gregorian 
      calendar, so the conversion is performed via a proleptic Gregorian
      calendar.
*/

#include "scdtl_6.h"
#include "ifc_2.h"

double ifc_date_to_JD0 (struct DATE_INFO *date)
{
   double jd;
   struct DATE_INFO date1;

   date1 = ifc_date_to_gregorian_proleptic (date);
   jd = gregorian_proleptic_to_JD0 (&date1);
   
   return (jd);
}

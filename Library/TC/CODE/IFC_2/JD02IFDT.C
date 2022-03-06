/* jd02ifdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian Day number to its corresponding International 
   Fixed Calendar (IFC) date.
   
   INPUTS:
   1. jd, type double, the Julian Day number to convert to an IFC date.
   
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure, containing the 
      IFC date desired.
   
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

struct DATE_INFO JD0_to_ifc_date (double jd)
{
   struct DATE_INFO date1, date2;
 
   date1 = JD0_to_gregorian_proleptic (jd);
   date2 = gregorian_proleptic_to_ifc_date (&date1);

   return (date2);
}

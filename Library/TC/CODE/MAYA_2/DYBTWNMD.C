/* dybtwnmd.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return the number of days between two MAYA_DATE dates.
   
   INPUTS:
   1. md1, pointer to MAYA_DATE structure, containing the first date.
   2. md2, pointer to MAYA_DATE structure, containing the second date.
   
   OUTPUTS:
   1. Returned by routine, type double, the difference (md1 - md2) in days.
   
   NOTES:
   1. Note that the difference is (md1 - md2), so the ORDER of the dates
      determines the SIGN of the result, although the absolute value is
      the same. The sign can be used to determine which of the two dates
      is the earlier.
*/

#include "scdtl_2.h"
#include "maya_2.h"

double days_between_maya_dates (struct MAYA_DATE *md1, struct MAYA_DATE *md2)
{
   double d1, d2;
   
   d1 = maya_date_to_JD0 (md1);
   d2 = maya_date_to_JD0 (md2);
   
   return ((d1 - d2));
}

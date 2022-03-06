/* mdndayaf.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return the MAYA_DATE date which occurs N days
   after a given MAYA_DATE date. This allows the calculation of dates
   which are separated by a number of days within the Maya calendar.
   
   INPUTS:
   1. n, type double, the number of days to use.
   
   2. md1, pointer to the MAYA_DATE structure which represents the given 
      date, from which the new date will be calculated.
   
   OUTPUTS:
   1. Returned by routine, a MAYA_DATE structure containing the new date.
   
   NOTES:
   1. This routine allows negative 'n', which in effect is the same as the
      use of the 'maya_date_N_days_before_date' routine with positive 
      'n'.
      
   2. The input 'n' is not validated for values greater than 2879965, 
      which is the maximum possible CR_DATE.
      
   3. It is possible to 'overflow' into invalid dates, by using an 'n' 
      which, when added to the CR_DATE sum of the date, will exceed 2879965.
      
   4. Likewise, 'underflow' is possible using negative 'n', which when added 
      to the CR_DATE sum, will be less than 0.
*/

#include "maya_2.h"

struct MAYA_DATE maya_date_N_days_after_date (double n, struct MAYA_DATE *md1)
{
   struct MAYA_DATE md2;
   double jd;

   jd = maya_date_to_JD0 (md1);
   jd += n;
   md2 = JD0_to_maya_date (jd);
   
   return (md2);
}

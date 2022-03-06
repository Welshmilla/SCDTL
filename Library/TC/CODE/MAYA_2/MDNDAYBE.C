/* mdndaybe.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to return the MAYA_DATE date which occurs N days
   before a given MAYA_DATE date. This allows the calculation of dates
   which are separated by a number of days within the Maya calendar.
   
   INPUTS:
   1. n, type double, the number of days to use.
   
   OUTPUTS:
   1. Returned by routine, pointer to a MAYA_DATE structure, containing 
      the date which is N days before the given Maya date.
   
   NOTES:
   1. This routine allows negative 'n', which in effect is the same as the
      use of the 'maya_date_N_days_after_date' routine with positive 
      'n'. 
      
   2. The input 'n' is not validated for values greater than 2879965,
      which is the maximum possible CR_DATE.
      
   3. It is possible to 'overflow' into invalid dates, by using a 
      negative 'n' which, when subtracted from the CR_DATE sum of the 
      date, will exceed 2879965. 
      
   4. Likewise, 'underflow' is possible using an 'n', which when subtracted 
      from the CR_DATE sum, will be less than 0.
*/

#include "maya_2.h"

struct MAYA_DATE maya_date_N_days_before_date 
                 (double n, struct MAYA_DATE *md1)
{
   double jd;
   struct MAYA_DATE md2;
   
   jd = maya_date_to_JD0 (md1);
   jd -= n;
   md2 = JD0_to_maya_date (jd);
   
   return (md2);
}

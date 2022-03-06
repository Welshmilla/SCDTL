/* makeluna.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine to create a LUNATION structure for use in Jewish calendar
   system applications, from integer inputs.
   
   INPUTS:
   1. weeks, type int, the number of weeks desired.
   2. days, type int, the number of days desired.
   3. hours, type int, the number of hours desired.
   4. halakim, type int, the number of 'helek' units, or 'parts' desired.
   
   OUTPUTS:
   1. Returned by routine, a LUNATION structure containing the inputs
      organized as a lunation.
      
   NOTES:
   1. This routine does not normalize the inputs. Normalization of inputs
      sets the units to modulo values, with carries to the next higher unit,
      as follows:
      
      1. There are 1080 halakim in one hour (one helek = 3 1/3 seconds).
      2. There are 24 hours in one day.
      3. There are 7 days in one week.
      4. There are 4 weeks (or 28 days) in one month. The LUNATION 
         structure is intended for applications in which months are
         discarded, retaining only the weeks, modulo 4.
         
      Use the 'normalize_luna ()' routine to perform this process.   
      
   2. This routine does not validate the inputs.
*/

#include "jewish_1.h"

struct LUNATION make_lunation (int weeks, int days, int hours, int halakim)
{
   struct LUNATION luna_out;
   
   luna_out.weeks = weeks;
   luna_out.days = days;
   luna_out.hours = hours;
   luna_out.halakim = halakim;
   
   return (luna_out);
}

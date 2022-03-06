/* makellun.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine to create a LONG_LUNA structure for use in Jewish calendar
   system applications, from long inputs.
   
   INPUTS:
   1. months, type long, the number of months desired.
   2. weeks, type long, the number of weeks desired.
   3. days, type long, the number of days desired.
   4. hours, type long, the number of hours desired.
   5. halakim, type long, the number of 'helek' units, or 'parts' desired.
   
   OUTPUTS:
   1. Returned by routine, a LONG_LUNA structure containing the inputs
      organized as a lunation.
      
   NOTES:
   1. This routine does not normalize the inputs. Normalization of inputs
      sets the units to modulo values, with carries to the next higher unit,
      as follows:
      
      1. There are 1080 halakim in one hour (one helek = 3 1/3 seconds).
      2. There are 24 hours in one day.
      3. There are 7 days in one week.
      4. There are 4 weeks (or 28 days) in one month. 
      5. The months are accumulated, since no higher unit is used.
         
      Use the 'normalize_long_luna ()' routine to perform this process.   
      
   2. This routine does not validate the inputs.
*/

#include "jewish_2.h"

struct LONG_LUNA make_long_luna 
       (long months, long weeks, long days, long hours, long halakim)
{
   struct LONG_LUNA luna_out;

   luna_out.months  = months;
   luna_out.weeks   = weeks;
   luna_out.days    = days;
   luna_out.hours   = hours;
   luna_out.halakim = halakim;
   
   return (luna_out);
}

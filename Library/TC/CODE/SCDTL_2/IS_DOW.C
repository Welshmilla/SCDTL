/* is_dow.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine which determines whether a particular date falls on a
   particular day of the week.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the date.
   2. dow_index, type int, the day-of-week index. The valid values are 
      defined in the header file "scdtl_1.h" as:
   
   0 = DOW_SUNDAY
   1 = DOW_MONDAY
   2 = DOW_TUESDAY
   3 = DOW_WEDNESDAY
   4 = DOW_THURSDAY
   5 = DOW_FRIDAY
   6 = DOW_SATURDAY
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the given
      input date falls on the given day of the week:
      
      0 = the date DOES NOT fall on the given day of the week.
      1 = the date DOES     fall on the given day of the week.
   
   NOTES:
   1. This routine does not validate the date.
   
   2. This routine checks the 'dow_index' input for validity, and alters
      it to fall in the range of 0 to 6, if it falls outside that range.
      No other validation is performed, and no warning is issued in this
      case.
      
   3. This routine assumes the standard SCDTL convention that Sunday is
      the first day of the week (DOW).   
*/

#include "scdtl_2.h"

int is_day_of_week (struct DATE_INFO *date, int dow_index)
{
   int input_index, calc_index;
   double jd;

   input_index = dow_index;
   
   if ( (input_index < 0) || (input_index > 6) )
      input_index = (input_index % 7);
      
   jd = date_to_JD0 (date);
   calc_index = day_of_week_index_JD0 (jd);
   
   if (calc_index == input_index)
      return (1);
   else
      return (0);   
}

/* valdatps.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine returns a '1' if the given date is valid in the 
   Persian Solar calendar, and returns a '0' if it is not valid.
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure containing the date to
      be examined for validity.
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator of the validity of the
      date in the Persian Solar calendar system. The significance of the 
      indicator is as follows:
      
      Indicator   Meaning
      ---------   ---------------------------------------------------
      
          0       The date IS NOT valid in the Persian Solar calendar
          1       The date IS     valid in the Persian Solar calendar
          
   NOTES:
   1. The following conditions constitute an invalid date in the Persian
      Solar calendar:
      
      1.1. Year less than 1.
      1.2. Month not in the range 1 through 12.
      1.3. Day less than 1, or greater than the largest value permitted
           for the year and month given.
*/

#include "persis_2.h"

int valid_date_persis (struct DATE_INFO *date)
{
   int y, m, d, max;
 
   y = date->year;
   m = date->month;
   d = date->day;
   
   if (y < 1)
      return (0);
      
   if ((m < 1) || (m > 12))
      return (0);
      
   if (d < 1)
      return (0);
      
   max = persis_days_in_month (y, m);
   
   if (d > max)
      return (0);
      
   return (1);              
}

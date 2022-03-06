/* date2lng.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Stores the values in a DATE_INFO structure into a single 'type long'
   date stamp variable.
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure containing the date
      to be stamped. Valid values for 'year' are integers. Valid 
      values for 'month' are 1 - 12. Valid values for 'day' are 1 - 31.
      
   OUTPUTS:
   1. Returned by routine, type long, the date stamp representation 
      of the date input.
      
   NOTES:
   1. Use the routine 'long_to_date ()' in this series to reverse the
      packing procedure of this routine and obtain the original date.
      
   2. This routine does not validate the input date. In particular,
      non-positive values of month or day may produce unpredictable 
      results.
      
   3. A negative value for input year produces the same output as a 
      positive year with the same absolute value. The routine should not
      be used for dates which cross the 'B.C./A.D.' boundary, if the
      dates on one side of the boundary must be distingushable from dates
      on the other. If an application does involve this situation, an
      additional variable should be defined to indicate negative years.
*/

#include "dateinfo.h"

long date_to_long (struct DATE_INFO *date)
{
   int neg;
   long y, m, d, stamp;
   
   y = (long) (date->year);
   m = (long) (date->month);
   d = (long) (date->day);
   neg = 0;
   
   if (y < 0L)
      {
      neg = 1;
      y = -y;
      }
      
   stamp = d + (m * 100L) + (y * 10000L);
   
   if (neg)
      stamp = -stamp;
      
   return (stamp);
}

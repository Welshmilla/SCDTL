/* wcdainmc.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month of The World Calendar (WC),
   observing the convention that the epagomenal 'Day Y' represents the
   31st day of the 12th month, and that the intercalary day 'Day L'
   represents the 31st day of the 6th month in leap years.

   INPUTS:
   1. int year, type int, a year in the WC, in the range of 1583 to
      32767.
   2. month, type int, in the range 1 to 12, representing the month.
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 12. Returns
      '0' for years prior to 1583.

   2. The World Calendar consists of 12 months in four quarters, each 
      quarter having a pattern in which the first month has 31 days,
      and the remaining two months have 30 days.
      
   3. The index is the actual normal month number, 1 - 12, so the month
      number can be used 'straight'.
      
   4. This routine returns the number of days in each month of 
      the WC while observing the convention that 'Day Y' is a 
      31st day of the 12th month and 'Day L' is a 31st day of the
      6th month. That convention is used in other routines in this 
      series, such as 'valid_date_wc ()'. To obtain the TRUE number 
      of days in a WC month, according to the WC definition, use the 
      related routine in this series, 'wc_days_in_month_true ()'.
*/

#include "worldc_2.h"

int wc_days_in_month_conv (int year, int month)
{
   int tab [12] = {31, 30, 30, 31, 30, 30, 31, 30, 30, 31, 30, 31};

    if (year < 1583)
       return (0);
          
   if ( (month < 1) || (month > 12) )
      return (0);

   if (wc_leap_year (year))
      tab [5]++;
      
   return (tab [month - 1]);       
}

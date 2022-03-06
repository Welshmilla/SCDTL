/* wcdainmt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the 'true' number of days in a given month of The World Calendar 
   (WC), using the WC definition of month which defines the epagomenal 
   and the intercalary days as NOT belonging to any month.

   INPUTS:
   1. month, type int, in the range 1 to 12, representing the month.
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 12.

   2. The World Calendar consists of 12 months in four quarters, each 
      quarter having a pattern in which the first month has 31 days,
      and the remaining two months have 30 days.
      
   3. The index is the actual normal month number, 1 - 12, so the month
      number can be used 'straight'.
      
   4. This routine returns the TRUE number of days in each month of 
      the WC, and does NOT observe the convention that 'Day Y' is a 
      31st day of the 12th month and 'Day L' is a 31st day of the
      6th month. That convention is used in other routines in this 
      series, such as 'valid_date_wc ()'. To obtain the number of days
      in a WC month while observing this convention, use the related
      routine in this series, 'wc_days_in_month_conv ()'.
*/

int wc_days_in_month_true (int month)
{
   int tab [12] = {31, 30, 30, 31, 30, 30, 31, 30, 30, 31, 30, 30};
   
   if ( (month < 1) || (month > 12) )
      return (0);

   return (tab [month - 1]);       
}

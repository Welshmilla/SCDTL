/* ifdainmt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the 'true' number of days in a given month of the International 
   Fixed Calendar (IFC), using the IFC definition of month which defines 
   the epagomenal and the intercalary days as NOT belonging to any month.

   INPUTS:
   1. month, type int, in the range 1 to 13, representing the month.
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 13.

   2. The International Fixed Calendar consists of 13 months of 28 days.
      
   3. The index is the actual normal month number, 1 - 13, so the month
      number can be used 'straight'.
      
   4. This routine returns the TRUE number of days in each month of 
      the IFC, and does NOT observe the convention that 'Skip Day' is a 
      29th day of the 13th month and 'Leap Day' is a 29th day of the
      6th month. That convention is used in other routines in this 
      series, such as 'valid_date_ifc ()'. To obtain the number of days
      in a IFC month while observing this convention, use the related
      routine in this series, 'ifc_days_in_month_conv ()'.
*/

int ifc_days_in_month_true (int month)
{
   if ( (month < 1) || (month > 13) )
      return (0);
   else
      return (28);
}

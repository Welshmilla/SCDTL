/* ifdainmc.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month of the International 
   Fixed Calendar (IFC), observing the convention that the epagomenal 
   'Skip Day' represents the 29th day of the 13th month, and that the 
   intercalary day 'Leap Day' represents the 29th day of the 6th month 
   in leap years.

   INPUTS:
   1. int year, type int, a year in the IFC, in the range of 1583 to
      32767.
   2. month, type int, in the range 1 to 13, representing the month.
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 13. Returns
      '0' for years prior to 1583.

   2. The IFC consists of 13 months of 28 days.
      
   3. The index is the actual normal month number, 1 - 13, so the month
      number can be used 'straight'.
      
   4. This routine returns the number of days in each month of 
      the IFC while observing the convention that 'Skip Day' is a 
      29th day of the 13th month and 'Leap Day' is a 29th day of the
      6th month. That convention is used in other routines in this 
      series, such as 'valid_date_ifc ()'. To obtain the TRUE number 
      of days in a IFC month, according to the IFC definition, use the 
      related routine in this series, 'ifc_days_in_month_true ()'.
*/

#include "ifc_2.h"

int ifc_days_in_month_conv (int year, int month)
{
    if (year < 1583)
       return (0);
          
   if ( (month < 1) || (month > 13) )
      return (0);

   if (month == 13)
      return (29);
      
   if (month == 6)
      {
      if (ifc_leap_year (year))
         return (29);
      }   

   return (28);
}

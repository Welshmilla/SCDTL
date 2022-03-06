/* podainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the number of days in a given month of the 
   Positivist calendar.
   
   INPUTS:
   1. month, type int, the month in the Positivist calendar for which
      the number of days is desired. Valid values are 1 through 15, 
      where 1 through 13 denote the usual 13 Positivist month numbers,
      and months 14 and 15 are reserved to indicate the two 'extra'
      days, 'Complementary' day and 'Leap' day, respectively.
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the input 
      month. Values are:
      
      1.1. Months 1 through 13 : 28
      1.2. Months 14 and 15    :  1
      
   NOTES:
   1. In the calendar proper, there are 13 months, and all months have 
      28 days. In this representation, the convention is used that the 
      'Complementary' Day (day 365) which has no DOW and belongs to no 
      month, is day 1 of month 14. Likewise, the 'Leap' Day (day 366), 
      which has no DOW and belongs to no month, is assigned to day 1, 
      month 15.
      
   2. The routine returns '0' for invalid month number. No other
      validation is performed, and no warning is issued in this case.   
*/

int positivist_days_in_month (int month)
{
   if ((month > 0) && (month < 14))
      return (28);
      
   if ((month == 14) || (month == 15))
      return (1);
      
   return (0);   
}

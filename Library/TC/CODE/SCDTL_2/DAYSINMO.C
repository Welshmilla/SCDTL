/* daysinmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month for the Western
   (Julian and Gregorian) calendar.

   INPUTS:
   1. month_index, integer in the range 1 to 12, representing the month,
      as follows:
      
      1  = January 
      2  = February
      ...
      12 = December
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the 
      indicated month.
   
   NOTES:
   1. Returns 0 for month values outside the range of 1 - 12.

   2. Returns 28 for February. A separate leap year check is required,
      if the year is of concern.
      
   3. The index is the actual normal month number, 1 - 12. The correction
      to begin indexing at zero occurs inside the routine, so the month
      number can be used 'straight'.
*/

int days_in_month (int month_index)
{
   int days_table [12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

   if ( (month_index < 1) || (month_index > 12) )
      return 0;

   return (days_table [month_index - 1]);
}

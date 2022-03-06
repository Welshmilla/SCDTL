/* indainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month of the Indian civil 
   calendar.

   INPUTS:
   1. month_index, integer in the range 1 to 12, representing the 
      month, as follows:

       1 = Caitra     5 = Sravana       9 = Agrahayana
       2 = Vaisakha   6 = Bhadra       10 = Pausa  
       3 = Jyaistha   7 = Asvina       11 = Magha         
       4 = Asadha     8 = Kartika      12 = Phalguna      
      
   OUTPUTS:
   1. return value, type int, the number of days in the indicated 
      month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 12.

   2. Returns '30' for the first month, Caitra. A separate leap 
      year check is required, if the year is of concern.
      
   3. The index is the actual normal month number, 1 - 12. The correction
      to begin indexing at zero occurs inside the routine, so the month
      number can be used 'straight'.
      
   4. Note that the number of days in a month essentially follows a 
      simple rule, that the first six months have 31 days, and the last 
      six months have 30 days. The single exception is the first month, 
      which has 30, but has 31 in a leap year. This rule is amenable to 
      expression by a simple calculation, but the table look-up is easier 
      to understand, provides better documentation, and can even be 
      faster, depending upon the actual compiled code.
*/

int indian_days_in_month (int month_index)
{
   int days_table [12] = {30, 31, 31, 31, 31, 31, 
                          30, 30, 30, 30, 30, 30};

   if ( (month_index < 1) || (month_index > 12) )
      return (0);

   return (days_table [month_index - 1]);
}

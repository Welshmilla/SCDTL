/* isdainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month of the Islamic calendar.

   INPUTS:
   1. month_index, integer in the range 1 to 12, representing the month,
      as follows:
      
       1 = Muharram   5 = Jumada I      9 = Ramadan  
       2 = Safar      6 = Jumada II    10 = Shawwal
       3 = Rabi'a I   7 = Rajab        11 = Dhu al-Q'adah
       4 = Rabi'a II  8 = Sha'ban      12 = Dhu al-Hijjah
      
   OUTPUTS:
   1. return value, int, the number of days in the indicated month.
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 12.

   2. Returns '29' for the twelfth month, Dhu al-Hijjah. A separate leap 
      year check is required, if the year is of concern.
      
   3. The index is the actual normal month number, 1 - 12. The correction
      to begin indexing at zero occurs inside the routine, so the month
      number can be used 'straight'.
      
   4. Note that the number of days in a month simply alter. Even-numbered 
      months have 30 days, while odd-numbered months have 29 days. This 
      scheme is deliberate, to approach the average synodic month length 
      of 29.5 days. The number of days in the 12th month changes to 30 
      in Islamic leap years.
      
      The number of days in the month could have been expressed as:
            
              (30 - ( (month_index - 1) % 2))
              
      but the table look-up is easier to understand, provides better 
      documentation, and can even be faster, depending upon the 
      actual compiled code.
*/

int islamic_days_in_month (int month_index)
{
   int days_table [12] = {30, 29, 30, 29, 30, 29, 
                          30, 29, 30, 29, 30, 29};

   if ( (month_index < 1) || (month_index > 12) )
      return (0);

   return (days_table [month_index - 1]);
}

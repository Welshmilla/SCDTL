/* pmdainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days in a given month of the Persian Yazdejird Era 
   calendar.

   INPUTS:
   1. month_index, integer in the range 1 to 13, representing the month.
      There are 12 months of 30 days, and an epagomenal period of 5 days,
      which occurs between the 8th and 9th months. This epagomenal period
      is considered to be a ninth month, and the ninth month is considered
      to be the tenth month, etc.
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the indicated 
      month. The value returned is as follows:
      
      Month    Month    Number 
      Number   Index    of days
      -----    -----    -------
      
      1         1         30
      2         2         30
      3         3         30
      4         4         30
      5         5         30
      6         6         30
      7         7         30
      8         8         30
    epag.       9          5
      9        10         30
     10        11         30
     11        12         30
     12        13         30
   
   NOTES:
   1. Returns '0' for month values outside the range of 1 - 13.

   2. Returns '5' for the ninth month. The Persian mobile Yazdejird Era 
      calendar consists of 12 months of 30 days, and an epagomenal period 
      of 5 days, to make a total of 365 days. 
      
   3. The index is the actual month number for months 1 through 8. The 
      epagomenal period is considered a ninth 'month', so the index for 
      months 9 through 12 is incremented by one.
*/

int persim_days_in_month (int month_index)
{
   if ( (month_index < 1) || (month_index > 13) )
      return (0);

   if ( (month_index > 0) && (month_index < 9))
       return (30);
       
   if ( (month_index > 9) && (month_index < 14))
       return (30);    
       
   if (month_index == 9)
      return (5);
      
   return (0);       
}

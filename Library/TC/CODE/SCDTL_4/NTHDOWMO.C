/* nthdowmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date corresponding to the Nth day of the week, for a given
   month and year. I.e., this routine returns the date for "the fourth
   Thursday" of a given month and year, or "the first Tuesday" of a given
   month and year.
   
   INPUTS:
   1. n, type int, the number indicating the sequence number desired
      for the chosen day of the week. Valid values cannot be less than
      1, nor can they ever be greater than 5. 
   2. dow_index, type int, the index indicating which day of the week is
      desired. Valid values are 0 (Sunday) through 6 (Saturday).
   3. month, type int, the month. Valid values are 1 to 12, with the
      usual assignment (1 = January, 12 = December).
   4. year, type int, the year. Valid values are the values allowed by
      the type int.   
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date
      corresponding to the 'Nth' day of the week (DOW) in the month 
      and year given. In the event of an error, the routine returns 
      a date consisting of the year, month and day set to zero.
      
   NOTES:
   1. The routine returns a an error indication, of a date consisting 
      entirely of zeroes, in the following events:
      
      1.1. The value of 'n' is invalid.
      1.2. The value of 'dow_index' is invalid.
      1.3. The value of 'month' is invalid.
      1.4. The date which results from the calculation lies outside
           the month and year input. This error would normally arise
           by setting 'n' to a value greater than the maximum value 
           which it can have for the given month and year. The maximum
           value for 'n' is 4, or 5, depending upon the month, year
           and DOW input. The month of October of the year 1582 is the
           single exception to this rule, for which case the maximum
           value for 'n' is 3 for all values of 'dow_index'.
           
           This routine will calculate a date, given an 'n' of, say, 5, 
           and the DOW will be match the 'dow_index' given, but if the 
           date should fall outside the given month (and/or given year), 
           then this routine returns an error condition.

   2. This routine works in three basic steps:
   
      2.1. Find the DOW of the first day of the given month and year.
      2.2. Find the date of the first DOW matching the input DOW.
      2.3. Find the date of the 'n' th DOW matching the input DOW.
              
*/

#include "scdtl_2.h"

struct DATE_INFO Nth_DOW_of_month (int n, int dow_index, int month, int year)
{
   int index, diff;
   double jd;
   struct DATE_INFO date;
   
   date = make_date (0, 0, 0);
   
   if ( (n < 1) || (n > 5) )
      return (date);
      
   if ( (dow_index < 0) || (dow_index > 6) )
      return (date);
      
   if ( (month < 1) || (month > 12) )
      return (date);

   date = make_date (year, month, 1);
   jd = date_to_JD0 (&date);
   index = day_of_week_index_JD0 (jd);
   diff = (dow_index - index);

/* 
   If diff = 0 below, 1st of the month is 1st DOW already, no adjustment 
   is required. The 'diff' is the adjustment from the 1st of the month
   required to get to the first DOW matching the 'dow_index' given.
*/

   if (diff < 0)
      jd += (double) (7 + diff);
   else
      {
      if (diff > 0)
         jd += (double) (diff);
      }                             
 
 /* 
    The condition 'n < 1' has already been eliminated as an error, 
    so the 'else' below covers the condition of 'n > 1'.
 */
    
   if (n == 1)
      date = JD0_to_date (jd);
   else
      {
      jd += (double) ((n - 1) * 7);
      date = JD0_to_date (jd);
      }

/* 
   Check that the resulting date is still within the range of the
   input month and year. Restriction of 'n' to values less than 6
   prevents the calculated date from matching on month but falling
   into a different year.
*/

   if ( (date.month != month) || (date.year != year) )
      date = make_date (0, 0, 0);
      
   return (date);   
}

/* nfulwknd.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date of the Saturday beginning the Nth full weekend
   of the given month and year.

   INPUTS:
   1. n, type int, the ordinal identifier for the desired full weekend
      in the given month and year. Valid values are 1 through 5, in
      general. Values 1 through 3 are valid for all months and years.
      Value 4 is valid for most months and years, value 5 is valid for
      some months and years.
      
   2. month, type int, the month (1 through 12) for which the Nth
      full weekend is desired.
      
   3. year, type int, the year (A.D., in the Western calendar) for 
      which the Nth full weekend is desired.

   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date of
      the Saturday beginning the Nth full weekend of the given year and 
      month. In the event of error, this date is set to all zeroes.

   NOTES:
   1. A weekend is considered to be a two-day period, consisting of
      a Saturday and the Sunday which immediately follows.

   2. A 'full' weekend is a weekend in which both days occur in the 
      same month.

   3. The routine returns a date of all zeroes in the event of error.
      Possible errors are:

      3.1. Input 'n' is invalid (less than 1 or greater than 5).
      3.2. The input month does not contain an 'n'th Saturday.
      3.3. The input month does not contain an 'n'th full weekend.

   4. The following table may be used to derive valid values for 'n',
      where N is the number of full weekends and M is the minimum
      number of days in a month required to produce N full weekends:

      N : 1 2  3  4  5  6
      M : 2 9 16 23 30 37

      Therefore, the five following conclusions may be drawn:

      4.1. All months can have 4 full weekends, since all months have
           at least 23 days.
      4.2. February can never have 5 full weekends, since 30 days
           are required, and February can only have 29 days.
      4.3. All months except February can have 5 full weekends, since
           all months except February have at least 30 days.
      4.4. No month can have 6 full weekends, since no month has the
           minimum required 37 days.
      4.5. The expression for M, in terms of N, is (7N - 5).

    5. We may consider the reverse situation, involving the maximum number 
       of days which may elapse without the occurrence of a full weekend.
       In all cases, this situation involves a month which starts on Sunday.
       For the following table, N is the number of full weekends, and M is
       the maximum number of days possible without producing N full weekends:
       
       N : 1  2  3  4  5
       M : 7 14 21 28 35
  
       Therefore, we may draw the following additional conclusions:
       
       5.1. February can have a maximum of only 3 full weekends, in the 
            case of common years, when 1 February is a Sunday (type 5 year).
            
       5.2. No other month can have only 3 full weekends, since all other 
            months have more than 28 days (including February in leap years).
            
       5.3. The expression for M, in terms of N, is simply (7N).
*/

#include "scdtl_2.h"
#include "scdtl_4.h"

struct DATE_INFO Nth_full_weekend (int n, int month, int year)
{
   struct DATE_INFO date_0, date_1, date_2;
   double jd;
   
   date_0 = make_date (0, 0, 0);
   
   if ( (n < 1) || (n > 5) )
      return (date_0);
      
   date_1 = Nth_DOW_of_month (n, DOW_SATURDAY, month, year);
   
   if ((date_1.year == 0) && (date_1.month == 0) && (date_1.day == 0))
      return (date_0);
   else
      {
      jd = date_to_JD0 (&date_1);
      jd = jd + 1.0;
      date_2 = JD0_to_date (jd);
      
      if (date_2.month == month)
         return (date_1);
      else
         return (date_0);   
      }
}

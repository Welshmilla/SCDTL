/* num_dows.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days of the week (DOWs) of a given type for
   a given month and year. E.g., this routine returns the number of
   Sundays in February, 1809.
   
   INPUTS:
   1. dow_index, type int, the index indicating which day of the week is
      desired. Valid values are 0 (Sunday) through 6 (Saturday).
   2. month, type int, the month desired. Valid values are 1 through 12,
      with the usual assignment (1 = January, 12 = December).
   3. year, type int, the year desired. Valid values are the range
      for type int.   
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days of the week of
      the given type in the particular month and year specified.
      
   NOTES:
   1. The routine returns an error indication of zero, in the 
      following events:
      
      1.1. The value of 'dow_index' is invalid.
      1.2. The value of 'month' is invalid.
      1.3. The maximum number of DOWs of the specified type is not
           4 or 5, except in the special case of October 1582.

   2. The case of October 1582 is a special case. This month contains
      the Julian-Gregorian calendar boundary, and contains only 21
      days. The date 1 October 1582 is a Monday, and 31 October 1582
      is a Sunday. There are exactly 3 occurences of each DOW in this
      one special case.

   3. This routine depends upon the fact that all months (except the
      special case above) in the Western calendar contain either
      4 or 5 occurences of a given DOW. Therefore, the routine works 
      in four basic steps:
   
      3.1. Eliminate invalid inputs, returning '0'.
      3.2. Return '3' for the special case of October 1582.
      3.3. Look for the 5th DOW of the given type in the month and year.
           If this is found, return '5', since 5 is a maximum.
      3.4. If the 5th DOW is not found, look for a 4th DOW of the
           given type. If this is found, return '4', since a 5th DOW does
           not exist, and a 3rd DOW cannot be a maximum. If a 4th DOW is 
           not found, return a '0' indicator.     
*/

#include "dateinfo.h"
#include "scdtl_4.h"

int number_of_DOWs_in_month (int dow_index, int month, int year)
{
   struct DATE_INFO date;
      
   if ( (dow_index < 0) || (dow_index > 6) )
      return (0);
      
   if ( (month < 1) || (month > 12) )
      return (0);

   if ( (year == 1582) && (month == 10) )
      return (3);

   date = Nth_DOW_of_month (5, dow_index, month, year);
   
   if (date.day != 0)      
      return (5);
   else
      {
      date = Nth_DOW_of_month (4, dow_index, month, year);
      
      if (date.day != 0)
         return (4);
      else
         return (0);   
      }   
}

/* dan2psdt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns a date in the Persian Solar calendar which contains 
   the day and month corresponding to the number of the day within the 
   year. 
   
   INPUTS:
   1. year, type int, the year in the Persian Solar calendar for which the
      the day number is to be converted to a date. This variable is passed
      to the output in 'date.year'. Valid values are 1 through 32767.
      
   2. n, type int, an integer which identifies the sequential number of
      the day within the year. Valid values are 1 through 365 in common
      years, and 1 through 366 in leap years.
   
   OUTPUTS:
   1. Returned by routine, a structure of type DATE_INFO which contains
      the full date corresponding to the year and day number input. The
      variable 'date.year' contains 'year', and the variables 'date.month'
      and 'date.day' contain the calculated month and day, respectively.
      
   NOTES:
   1. The 'tab' array contains the day count at the beginning of each 
      month.
   
   2. The routine returns a date of {0, 0, 0} if 'year' is less than 1, 
      or 'n' is less than 1 or greater than 365 in common years and 366 
      in leap years. No other validation is performed and no warning is
      issued in these cases.
      
   3. This routine is, in effect, the inverse of the routine in this
      series, 'persis_day_number ()'.   
*/

#include "scdtl_2.h"
#include "persis_2.h"

struct DATE_INFO day_number_to_persis_date (int year, int n)
{
   int m, stop;
   int tab [13] = {1, 32, 63, 94, 125, 156, 187, 
                   217, 247, 277, 307, 337, 366};
   struct DATE_INFO date;
   
   date = make_date (0, 0, 0);
   
   if (year < 1)
      return (date);
   
   if ((n < 1) || (n > 366))
      return (date);
      
   if (n > 365)
      {
      if (!persis_leap_year (year))
         return (date);
      }
      
   date.year = year;
   m = 0;
   stop = 0;

   if (persis_leap_year (year))
      tab [12]++;
   
   while (stop == 0)
         {
         m++;
         
         if (m > 12)
            stop = 1;
            
         if (n < tab [m])
            {
            date.month = m;
            date.day = n - tab [m - 1] + 1;
            stop = 1;
            }   
         }
         
   return (date);
}

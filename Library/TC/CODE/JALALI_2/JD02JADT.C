/* jd02jadt.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+

   This routine returns the Jalali calendar date corresponding to
   a given Julian Day number.
      
   INPUTS:
   1. jd, type double, the Julian Day number corresponding to the date 
      to be output as a day in the Jalali calendar. Valid values are
      1948320.0 to 13916218.0 . The fractional portion of the input is
      ignored in the conversion.
      
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure corresponding to the 
      Julian Day number and representing a date in the Jalali calendar.
      
   NOTES:
   1. The meanings of internal variables and constants used are:
   
      b33 : the number of complete 33-year blocks (each of 12053 days)
      r33 : the number of days outside complete 33-year blocks
      tab1 : array of numbers of cumulative days prior to given year
             within a 33-year cycle
      tab2 : array of numbers of cumulative days prior to a given month
             within a given year
      dr : number of days remaining outside complete years
      
      1948319 : constant JD# = A.D. 622 March 17, the day before the
                epoch of A.D. 622 March 18.
                
      This constant is derived from knowledge of the structure of the
      calendar, and from the additional datum that 1372/1/1 (YMD) in
      the Jalali calendar is equivalent to the date 1993 March 21 in
      the Gregorian calendar. The epoch can be calculated from these
      data, in the following way. 1372 = 41 * 33 + 19, so there are
      41 complete 33-year cycles and 18 complete years between the epoch
      of 1/1/1 and 1372/1/1. The 41 cycles account for 41 * 12053 =
      494173 days. The 18 years account for 5*366 + 13*365 = 6575 days,
      with 1354 being year 1 in the incomplete 33-year cycle. The total
      number of days is thus 494173 + 6575 = 500748 days. Given that
      1993 March 21 is JD# 22449068, then the JD# of the epoch is given
      by 2449068 - 500748 = 1948320, which is A.D. 622 March 18, or
      1 Farvardin of year 1 in the Jalali calendar.
  
   2. For dates prior to JD# 1948320 (1/1/1) or after JD# 13916218
      (32767/12/29), the routine returns a date of {0, 0, 0}. No other 
      validation is performed, and no warning is issued in these cases.
*/

#include "jalali_2.h"

struct DATE_INFO JD0_to_jalali_date (double jd)
{
   int stop, yi, mi, dr, b33, r33;
   int tab1 [34] = {0, 366, 731, 1096, 1461, 1827, 2192, 2557, 2922,
                    3288, 3653, 4018, 4383, 4749, 5114, 5479, 5844,
                    6210, 6575, 6940, 7305, 7670, 8036, 8401, 8766,
                    9131, 9497, 9862, 10227, 10592, 10958, 11323,
                    11688, 12053};
   int tab2 [13] = {0, 31, 62, 93, 124, 155, 186, 
                    216, 246, 276, 306, 336, 365};
   long jdl;
   struct DATE_INFO date;

   date.year = 0;
   date.month = 0;
   date.day = 0;

   jdl= (long) jd;
   
   if ((jdl < 1948320L) || (jdl > 13916218L))
      return (date);
   
   jdl -= 1948319L;
   b33 = (int) (jdl / 12053L);
   r33 = (int) (jdl % 12053L);
   
/* Special case of last day in 33-year block. Year is always common,
   so month and day are always known.
*/
      
   if (r33 == 0)
      {
      date.year = (int) (b33 * 33L);
      date.month = 12;
      date.day = 29;
      
      return (date);
      }
   
   yi = 0;
   stop = 0;
   
   while (!stop)
         {
         if (r33 > tab1 [yi])
            yi++;
         else
            stop = 1;   
         }
         
   date.year = (int) (b33 * 33L) + yi;
   dr = r33 - tab1 [yi - 1];
   
   if (jalali_leap_year (date.year))
      tab2 [12]++;
      
   mi = 0;
   stop = 0;
   
   while (!stop)
         {
         if (dr > tab2 [mi])
            mi++;
         else
            stop = 1;   
         }
   
   date.month = mi;
   date.day = dr - tab2 [mi - 1];
   
   return (date);
}

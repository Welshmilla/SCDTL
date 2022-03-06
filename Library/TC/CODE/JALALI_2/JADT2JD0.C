/* jadt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the Julian Day number for a given Jalali calendar
   date.
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure containing the date in 
      the Jalali calendar to be converted to its equivalent Julian Day
      number.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number 
      corresponding to the Jalali calendar date input.
      
   NOTES:
   1. This routine returns a JD# of '0.0' if the input date is invalid
      by the rules of the Jalali calendar.
      
   2. The meanings of internal variables and constants used are:
   
      pb : the number of complete prior 33-year blocks (each of 12053 days)
      r : the number of complete prior years
      tab1 : array of numbers of cumulative days prior to given year
             within a 33-year cycle
      tab2 : array of numbers of cumulative days prior to a given month
             within a given year
      py : number of days in complete prior years
      pm : number of days in complete prior months
      pd : number of complete prior days
      1948320 : constant JD# = A.D. 622 March 18, the Jalali epoch.
*/

#include "jalali_2.h"

double jalali_date_to_JD0 (struct DATE_INFO *date)
{
   int tab1 [34] = {0, 366, 731, 1096, 1461, 1827, 2192, 2557, 2922,
                    3288, 3653, 4018, 4383, 4749, 5114, 5479, 5844,
                    6210, 6575, 6940, 7305, 7670, 8036, 8401, 8766,
                    9131, 9497, 9862, 10227, 10592, 10958, 11323,
                    11688, 12053};
   int tab2 [13] = {0, 31, 62, 93, 124, 155, 186, 
                    216, 246, 276, 306, 336, 365};
   double jd;
   int y, m, d, r, pb, py, pm, pd;
   long jdl;

   if (!valid_date_jalali (date))
      return (0.0);

   y = date->year;
   m = date->month;
   d = date->day;
   
   pb = y / 33;
   r = (int) (y % 33);
   
   if (r == 0)
      {
      pb--;
      r = 33;
      }
      
   py = tab1 [r - 1];
   pm = tab2 [m - 1];
   pd = d - 1;
   jdl = (long) pb * 12053L + (long) py + (long) pm + (long) pd;
   jdl += 1948320L;
   jd = (double) jdl;   
         
   return (jd);
}

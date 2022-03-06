/* dayn2dat.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date corresponding to the day number for a given year
   in the Western calendar. The day number is the 'day of the year' 
   (DOY), or count of days within one year.
   
   INPUTS:
   1. year, type int, the year in the Western calendar for which the
      date is desired. Valid values are positive and negative integers,
      including zero. Negative numbers correspond to years 'B.C.', using
      the formula '-N' corresponds to year 'N+1 B.C.'.
   
   2. day, type int, the day number of the year. This is the cardinal
      day count for the day within the given year. Valid values are:
      
      1. 1 to 365 for common years.
      2. 1 to 366 for leap years.
      3. 1 to 355 for the special case year of A.D. 1582.
         
   OUTPUTS:
   1. Returned by routine, a DATE_INFO structure containing the date
      corresponding to the day number input.
      
   NOTES:
   1. This routine validates the 'day' input. Invalid inputs result in
      the return of a DATE_INFO structure in which the year is set to 
      the 'year' input, and the month and day are set to '0'.
   
   2. This routine is consistent with the usage of its inverse routine
      in this series, 'date_to_day_number ()', as well as the convention
      used by the Julian Day number system. The dates 05 October 1582 
      through 14 October 1582 are treated as non-existent dates. For 
      'year' = 1582, input of 'day' = '277' returns 04 October 1582, 
      while input of 'day' = '278' returns 15 October 1582.
      
   3. This routine uses an auxiliary routine, 'dayn2dat_aux ()', which
      is specific to this routine.   
*/

#include "scdtl_2.h"

struct DATE_INFO day_number_to_date (int year, int day)
{

/* 
   Arrays contain the day count at the beginning of each month.
   Array 'tab1' is for common years.
   Array 'tab2' is for leap years.
   Array 'tab3' is for the special case of year = 1582.
*/
   
   int tab1 [13] = {1, 32, 60, 91, 121, 152, 182, 
                    213, 244, 274, 305, 335, 366};
                    
   int tab2 [13] = {1, 32, 61, 92, 122, 153, 183, 
                    214, 245, 275, 306, 336, 367};
                    
   int tab3 [13] = {1, 32, 60, 91, 121, 152, 182, 
                    213, 244, 274, 295, 325, 356};
   
   struct DATE_INFO date;
   void dayn2dat_aux (int day, int tab [], struct DATE_INFO *date);
   
   date.year = year;
   date.month = 0;
   date.day = 0;
   
   if ( (day < 1) || (day > 366) )
      return (date);
      
   if (year > 1582)
      {
      if (gregorian_leap_year (year))
         {
         dayn2dat_aux (day, tab2, &date);
         return (date);
         }
      else
         {
         if (day > 365)
            return (date);
         else
            {
            dayn2dat_aux (day, tab1, &date);
            return (date);
            }   
         }   
      }
      
   if (year < 1582)
      {
      if (julian_leap_year (year))
         {
         dayn2dat_aux (day, tab2, &date);
         return (date);
         }
      else
         {
         if (day > 365)
            return (date);
         else
            {
            dayn2dat_aux (day, tab1, &date);
            return (date);
            }   
         }   
      }   

/* Special case of year = 1582 */

   if (day > 355)
      return (date);
   else
      {
      dayn2dat_aux (day, tab3, &date);
      
      if (date.month == 10)
         {
         if (date.day > 4)
            date.day += 10;
         }
         
      return (date);
      }            
}

/* 
   Auxiliary routine returns the month and day, given the day number
   and the 'look-up table' array.
*/

void dayn2dat_aux (int day, int tab [], struct DATE_INFO *date)
{
   int m, stop;
   
   m = 0;
   stop = 0;
   
   while (stop == 0)
         {
         m++;
         
         if (m > 12)
            stop = 1;
         
         if (day < tab [m])
            {
            date->month = m;
            date->day = day - tab [m - 1] + 1;
            stop = 1;
            }
         }
 
   return;        
}

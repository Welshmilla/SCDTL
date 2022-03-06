/* dowindex.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the day of the week index for a given DATE_INFO date in the
   Gregorian calendar system. Valid range for inputs is 15 October 1582 
   to 31 December 32767.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure containing the date for which
      the day of the week (DOW) is desired.
   
   OUTPUTS:
   1. Returned by routine, type int, an integer coding the day of the week 
      on which the given input date falls, as follows:
      
      0 = Sunday
      1 = Monday
      2 = Tuesday
      3 = Wednesday
      4 = Thursday
      5 = Friday
      6 = Saturday
      
   NOTES:
   1. This function does not validate input date. To validate the date 
      input prior to use, use the function 'valid_date_gregorian ()'.
   
   2. The algorithm does not function properly for dates outside the
      Gregorian calendar system. Use the function 'day_of_week_index_JD0 ()'
      for a function with utility across Julian and Gregorian calendar 
      systems. This latter function requires a prior conversion of the date
      to a 'type double' Julian Day number.
      
   3. This function is based upon an algorithm known as "Zeller's 
      Congruence".
*/

#include "scdtl_1.h"

int day_of_week_index (struct DATE_INFO *date)
{
   int index, day, month, year;

   day = date->day;
   month = date->month;
   year = date->year;

   if (month > 2)
      month -= 2;
   else
      {
      month += 10;
      year--;
      }

   index = ((13 * month - 1) / 5) + day + (year % 100) 
           + ((year % 100) / 4) + ((year / 100) / 4) 
           - 2 * (year / 100) + 77;
           
   index = index - 7 * (index / 7);

   if (index == 7)
      index = 0;

   return (index);
}

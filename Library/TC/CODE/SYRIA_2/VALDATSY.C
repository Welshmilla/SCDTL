/* valdatsy.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the Syrian 
   calendar system.

   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the Syrian 
      calendar date to be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, with the following values:
      
      0 = input date is INVALID in the Syrian calendar system.
      1 = input date is   VALID in the Syrian calendar system.
      
   NOTES:
   1. To validate dates in the Western calendar system, use the routine
      'valid_date_julian' for Julian dates and 'valid_date_gregorian'
      for Gregorian dates.
      
   2. The input date is a date in the Syrian calendar system, not a 
      Western calendar system.
      
   3. Valid years in the Syrian calendar are positive integers (> 0).
      Valid months are 1 to 12. Valid days are as follows:
      
      Month  Maximum valid day 
      -----  -----------------
      1       31
      2       30
      3       31
      4       31
      5       28, 29 in leap years
      6       31     
      7       30
      8       31
      9       30
      10      31
      11      31
      12      30
*/

#include "syria_2.h"

int valid_date_syrian (struct DATE_INFO *date)
{
   int year, month, day, last;
   int tab [12] = {31, 30, 31, 31, 28, 31, 30, 31, 30, 31, 31, 30};

   year = date->year;
   month = date->month;
   day = date->day;

   if (year < 1)
      return (0);
      
   if ( (month > 12) || (month < 1) )
      return (0);
      
   if ( (day > 31) || (day < 1) )
      return (0);   

   last = tab [month - 1];
   
   if (month == 5)
      {
      if (syrian_leap_year (year))
         last++;
      }   

   if (day > last)
      return (0);
   else
      return (1);   
}

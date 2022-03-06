/* valdatpm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the Persian 
   Yazdejird Era calendar system.

   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the Persian 
      date to be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, with the following values:
      
      0 = input date is INVALID in Persian Yazdejird Era calendar system.
      1 = input date is   VALID in Persian Yazdejird Era calendar system.
      
   NOTES:
   1. To validate dates in the Western calendar system, use the routine
      'valid_date_julian' for Julian dates and 'valid_date_gregorian'
      for Gregorian dates.
      
   2. The input date is a date in the Persian Yazdejird Era calendar system, 
      not a Western system.
      
   3. Valid years in the Persian Yazdejird Era are positive integers (> 0).
      Valid months are 1 to 13. The epagomena are reckoned as the ninth
      month, and the ninth month is reckoned as the tenth, etc. Thus, 
      valid days are 1 to 30 for months 1 to 8, and 10 to 13, and 1 to 5
      for month 9, the epagomenal period.   
*/

#include "dateinfo.h"

int valid_date_persim (struct DATE_INFO *date)
{
   int year, month, day;

   year = date->year;
   month = date->month;
   day = date->day;

   if (year < 1)
      return (0);
      
   if ( (month > 13) || (month < 1) )
      return (0);
      
   if ( (day > 30) || (day < 1) )
      return (0);   

   if (month == 9)
      {
      if (day > 5)
         return (0);
      }   

   return (1);   
}

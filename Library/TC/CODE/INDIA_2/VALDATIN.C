/* valdatin.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the Indian 
   civil calendar system. 
   
   INPUTS:
   1. d, pointer to a DATE_INFO structure, containing the Indian date 
      to be validated.
   
   OUTPUTS:
   1. return value, type int, with the following values:
      
      0 = input date IS NOT VALID in the Indian civil calendar system.
      1 = input date IS     VALID in the Indian civil calendar system.
      
   NOTES:
   1. To validate dates in the Western calendar system, use the routine
      'valid_date_julian' for Julian dates and 'valid_date_gregorian'
      for Gregorian dates.
      
   2. The input date is a date in the Indian civil calendar system, not 
      the Western calendar system.   
      
   3. Valid dates are those which conform to the usage of the reformed 
      Indian calendar, established in 1957. In this calendar, the date 
      'Saka Era 1879 Caitra 1' is set to correspond to the Western date 
      of 'A.D. 1957 March 22'. 
   
      Dates prior to the date of 'Saka Era 1 Caitra 1' (year 1, month 1,
      day 1) are invalid in the Indian civil calendar system. This date
      corresponds to the Western date, 'A.D. 79 March 24'.
   
*/

#include "india_2.h"

int valid_date_indian (struct DATE_INFO *date)
{
   int year, month, day;
   int days_in_month [12] = {30, 31, 31, 31, 31, 31, 
                             30, 30, 30, 30, 30, 30};

   year = date->year;
   month = date->month;
   day = date->day;

   if (year < 1)
      return (0);
      
   if ( (month > 12) || (month < 1) )
      return (0);
      
   if ( (day > 31) || (day < 1) )
      return (0);   

   if (month == 1)
      {
      if (indian_leap_year (year) )
         days_in_month [0] = 31;
      }

   if (day > days_in_month [month - 1])
      return (0);
   else
      return (1);   
}

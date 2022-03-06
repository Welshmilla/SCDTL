/* valdatis.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the Islamic 
   calendar system.

   INPUTS:
   1. d, pointer to a DATE_INFO structure containing the Islamic date to 
      be validated.
   
   OUTPUTS:
   1. return value, type int, with the following values:
      
      0 = input date is INVALID in Islamic calendar system.
      1 = input date is   VALID in Islamic calendar system.
      
   NOTES:
   1. To validate dates in the Western calendar system, use the routine
      'valid_date_julian' for Julian dates and 'valid_date_gregorian'
      for Gregorian dates.
      
   2. The input date is a date in the Islamic calendar system, not a 
      Western system.   
*/

#include "islam_2.h"

int valid_date_islamic (struct DATE_INFO *date)
{
   int year, month, day;
   int days_in_month [12] = {30, 29, 30, 29, 30, 29, 
                             30, 29, 30, 29, 30, 29};

   year = date->year;
   month = date->month;
   day = date->day;

   if (year < 1)
      return (0);
      
   if ( (month > 12) || (month < 1) )
      return (0);
      
   if ( (day > 30) || (day < 1) )
      return (0);   

   if (month == 12)
      {
      if (islamic_leap_year (year) )
         days_in_month [11] = 30;
      }

   if (day > days_in_month [month - 1])
      return (0);
   else
      return (1);   
}

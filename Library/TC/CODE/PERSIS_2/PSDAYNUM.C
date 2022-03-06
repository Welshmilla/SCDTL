/* psdaynum.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of the day within a year for the given Persian Solar 
   calendar date. The day number is the sequential day count.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure containing the date for which
      the day number is desired.
      
   OUTPUTS:
   1. Returned by routine, type int, the number which represents the 
      sequential day count for the given date in the year. Valid values are
      1 through 365 in common years, and 1 through 366 in leap years.
      
   NOTES:
   1. The routine returns a value of '0' if the date is not a valid
      date in the Persian Solar calendar. No other validation is
      performed and no warning is issued in this case.
      
   2. The 'tab' array contains the number of days at the beginning of
      each month.
*/

#include "persis_2.h"

int persis_day_number (struct DATE_INFO *date)
{
   int tab [12] = {0, 31, 62, 93, 124, 155, 186, 216, 246, 276, 306, 336};
 
 
   if (!valid_date_persis (date))
      return (0);
      
   return (tab [date->month - 1] + date->day);
}

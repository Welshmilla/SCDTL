/* dayuntis.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days, from the present, until a given future date
   in the Islamic calendar system.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the given date.
   
   OUTPUTS:
   1. returned by routine, type double, the number of days between the 
      present date and the given date.
   
   NOTES:
   1. Routine assumes that the input date is in the future, and returns
      a positive value by subtracting the present date from it. If the
      input date falls before the present date, the routine will function
      properly, but return a negative value for the number of days. To
      obtain the number of days between a past date and the present, use
      the 'days_since_islamic_date' function.
      
   2. Routine assumes 'date' is in the Islamic calendar system.
*/

#include "islam_2.h"

double days_until_islamic_date (struct DATE_INFO *date)
{
   struct DATE_INFO today;
   
   today = islamic_date_today ();
   
   return (days_between_islamic_dates (date, &today) );
}

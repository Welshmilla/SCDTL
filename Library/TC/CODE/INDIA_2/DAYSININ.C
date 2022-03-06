/* daysinin.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days, from a given past date in the Indian 
   civil calendar system, to the present date.
   
   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the given date.
   
   OUTPUTS:
   1. Returned by routine, type double, the number of days between the 
      given date and the present date.
   
   NOTES:
   1. Routine assumes that the input date is in the past, and returns
      a positive value by subtracting it from the present date. If the
      input date falls after the present date, the routine will function
      properly, but return a negative value for the number of days. To
      obtain the number of days between the present and a future date, 
      use the 'days_until_indian_date' function.
      
   2. The input 'date' is assumed to be in the Indian civil calendar 
      system.
*/

#include "india_2.h"

double days_since_indian_date (struct DATE_INFO *date)
{
   struct DATE_INFO today;
   
   today = indian_date_today ();
   
   return (days_between_indian_dates (&today, date) );
}

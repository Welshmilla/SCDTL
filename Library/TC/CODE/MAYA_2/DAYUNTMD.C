/* dayuntmd.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days, from the present, until a given future date
   in the Maya calendar system.
   
   INPUTS:
   1. date, pointer to a MAYA_DATE structure, containing the given date.
   
   OUTPUTS:
   1. Returned by routine, type double, the number of days between the 
      present date and the given date.
   
   NOTES:
   1. Routine assumes that the input date is in the future, and returns
      a positive value by subtracting the present date from it. If the
      input date falls before the present date, the routine will function
      properly, but return a negative value for the number of days. To
      obtain the number of days between a past date and the present, use
      the 'days_since_maya_date' function.
      
   2. Routine assumes 'date' is in the Maya calendar system.
*/

#include "maya_2.h"

double days_until_maya_date (struct MAYA_DATE *date)
{
   struct MAYA_DATE today;
   
   today = maya_date_today ();
   
   return (days_between_maya_dates (date, &today) );
}

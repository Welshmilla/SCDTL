/* daysuntl.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days from the current system date until a 
   given future date.
   
   INPUTS:
   1. d, pointer to a DATE_INFO structure containing the given future date.
   
   OUTPUTS:
   1. Returned by routine, type double, the number of days between the 
      current system date and the given future date.
   
   NOTES:
   1. Routine assumes that the input date is in the future, and returns
      a positive value by subtracting the present date from it. If the
      input date falls before the present date, the routine will function
      properly, but return a negative value for the number of days. To
      obtain the number of days between a past date and the present, use
      the 'days_since_date ()' function.
      
   2. Routine will function properly for dates in the Julian calendar 
      system, back to 01 January -4712.
      
   3. For non-DOS systems, the function 'get_system_date ()' in the 
      SCDTL system must be redefined.
      
   4. The correctness of the value returned by this routine depends upon
      the correctness of the system date. If an application requires control
      over the system date, two options are available:
      
      4.1. Manipulate the system date with the 'set_system_date ()' 
           function.
      4.2. Use the 'days_between_dates ()' function instead.
*/

#include "scdtl_2.h"
#include "scdtl_3.h"

double days_until_date (struct DATE_INFO *d)
{
   struct DATE_INFO today;
   
   today = get_system_date ();
   
   return (days_between_dates (d, &today) );
}

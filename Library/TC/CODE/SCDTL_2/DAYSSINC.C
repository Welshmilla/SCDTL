/* dayssinc.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days, from a given past date, to the present date.
   
   INPUTS:
   1. d, pointer to a DATE_INFO structure containing the given past date.
   
   OUTPUTS:
   1. Returned by routine, type double, the number of days between the 
      given date and the present date.
   
   NOTES:
   1. Routine assumes that the input date is in the past, and returns
      a positive value by subtracting it from the present date. If the
      input date falls after the present date, the routine will function
      properly, but return a negative value for the number of days. To
      obtain the number of days between the present and a future date, 
      use the 'days_until_date ()' function in this series.
      
   2. Routine will function properly for dates in the Julian calendar 
      system, back to 01 January -4712.
      
   3. For non-DOS systems, the function 'get_system_date ()' in the SCDTL
      system must be redefined.
      
   4. The correctness of the returned value depends upon the correctness 
      of the system date. If an application requires control over the
      system date, two options are available:
      
      4.1. Manipulate the system date using the 'set_system_date ()' 
      function.
      4.2. Use the 'days_between_dates ()' function.
      
   5. The value returned by this routine contains a fractional part
      of zero, implying a whole number of days.   
*/

#include "scdtl_2.h"
#include "scdtl_3.h"

double days_since_date (struct DATE_INFO *d)
{
   struct DATE_INFO today;
   
   today = get_system_date ();
   
   return (days_between_dates (&today, d) );
}

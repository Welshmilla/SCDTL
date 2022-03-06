/* daybtwba.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days between two Baha'i dates.
   
   INPUTS:
   1. d1, pointer to type DATE_INFO, the first date.
   2. d2, pointer to type DATE_INFO, the second date.
   
   OUTPUTS:
   1. Returned by routine, type double, the difference (d1 - d2).
   
   NOTES:
   1. The number of days between the dates may be positive or negative,
      depending upon the relative relationship of the two input dates.
      Preservation of the sign allows the calling routine to determine
      the direction of this relationship.
      
   2. The dates are assumed to be in the Baha'i calendar system.
      
   3. Valid input values for dates are:
   
      3.1. year  : greater than 0.
      3.2. month : range 1 to 20.
      3.3. day   : range 1 to 19 (months 1 - 18 and 20),
                   range 1 to 4 (month 19, common year),
                   range 1 to 5 (month 19, leap year).
*/

#include "bahai_2.h"

double days_between_bahai_dates (struct DATE_INFO *d1, struct DATE_INFO *d2)
{
   return ( bahai_date_to_JD0 (d1) - bahai_date_to_JD0 (d2) );
}

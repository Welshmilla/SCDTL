/* daybtwps.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days between two Persian Solar dates.
   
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
      
   2. The dates are assumed to be in the Persian Solar calendar system.
      
   3. Valid input values for dates are:
   
      3.1. year  : range 1 to 32767.
      3.2. month : range 1 to 12.
      3.3. day   : range 1 to 31 (months 1 - 6),
                   range 1 to 30 (month 7 - 11),
                   range 1 to 29 (month 12), common years,
                   range 1 to 30 (month 12), leap years.
*/

#include "persis_2.h"

double days_between_persis_dates (struct DATE_INFO *d1, struct DATE_INFO *d2)
{
   return ( persis_date_to_JD0 (d1) - persis_date_to_JD0 (d2) );
}

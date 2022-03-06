/* daybtwma.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days between two Martian calendar dates.
   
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
      
   2. The dates are assumed to be in the Martian calendar system.
      
   3. Valid input values for dates are:
   
      3.1. year  : range 1 through 32767.
      3.2. month : range 1 through 12.
      3.3. day   : range 1 through 55 for months 1, 4, 7 and 10 in all years,
                   and month 12 in years evenly divisible by 23000.
                   range 1 through 56 for months 2, 3, 5, 6, 8, 9, 11 and 12
                   in common years.
                   range 1 through 57 for month 12 in leap years.
                   
  4. This routine does not validate the inputs.                 
*/

#include "mars_2.h"

double days_between_martian_dates (struct DATE_INFO *d1, struct DATE_INFO *d2)
{
   return ( martian_date_to_MD0 (d1) - martian_date_to_MD0 (d2) );
}

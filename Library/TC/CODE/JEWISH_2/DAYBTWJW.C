/* daybtwjw.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days between two Jewish calendar dates.
   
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
      
   2. The dates are assumed to be in the Jewish calendar system.
      
   3. Valid input values for dates are:
   
      3.1. year  : greater than 0.
      3.2. month : range 1 to 12.
      3.3. day   : range 1 to end of month, either 29 or 30.
*/

#include "jewish_2.h"

double days_between_jewish_dates (struct DATE_INFO *d1, 
                                   struct DATE_INFO *d2)
{
   return ( jewish_date_to_JD0 (d1) - jewish_date_to_JD0 (d2) );
}

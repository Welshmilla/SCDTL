/* daybtwfr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days between two French Revolutionary calendar 
   (FRC) dates.
   
   INPUTS:
   1. d1, pointer to type DATE_INFO, the first date.
   2. d2, pointer to type DATE_INFO, the second date.
   
   OUTPUTS:
   1. returned by routine, type double, the difference (d1 - d2).
   
   NOTES:
   1. The number of days between the dates may be positive or negative,
      depending upon the relative relationship of the two input dates.
      Preservation of the sign allows the calling routine to determine
      the direction of this relationship.
      
   2. The dates are assumed to be in the FRC system.
      
   3. Valid input values for dates are:
   
      3.1. year  : greater than 0.
      3.2. month : range 1 to 13.
      3.3. day   : range 1 to 30 for months 1 through 12,
                   range 1 through 5 for month 13 in common years,
                   range 1 through 6 for month 13 in leap years.
*/

#include "frc_2.h"

double days_between_frc_dates (struct DATE_INFO *d1, struct DATE_INFO *d2)
{
   return ( frc_date_to_JD0 (d1) - frc_date_to_JD0 (d2) );
}

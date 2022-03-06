/* daysbtwn.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days between two dates.
   
   INPUTS:
   1. d1, pointer to a DATE_INFO structure containing the first date.
   2. d2, pointer to a DATE_INFO structure containing the second date.
   
   OUTPUTS:
   1. Returned by routine, type double, the difference in days between
      the two dates, (d1 - d2).
   
   NOTES:
   1. The number of days between the dates may be positive or negative,
      depending upon the relative relationship of the two input dates.
      Preservation of the sign allows the calling routine to determine
      the direction of this relationship.
      
   2. The dates may be in either the Gregorian or Julian calendar systems.
      The routine converts either type of date properly to the corresponding
      Julian Day number.
      
   3. Valid input values for dates are:
      1. Julian calendar    : 01 January -4712 through 04 October 1582.
      2. Gregorian calendar : 15 October 1582 through 31 December 32767.
*/

#include "scdtl_2.h"

double days_between_dates (struct DATE_INFO *d1, struct DATE_INFO *d2)
{
   return ( date_to_JD0 (d1) - date_to_JD0 (d2) );
}

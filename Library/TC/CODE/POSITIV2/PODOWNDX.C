/* podowndx.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns an index for the day of the week (DOW) for a given
   date in the Positivist calendar.
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure, containing a date
      in the Positivist calendar. Valid values for Positivist dates
      are: 
      1. month : 1 through 15
      2. day   : 1 through 28 in months 1 - 13.
                 1 in month 14
                 1 in month 15
      3. year  : 1583 through INT_MAX (32767). Year values are 
         restricted to the Gregorian calendar in the SCDTL realization
         of this calendar.
         
   OUTPUTS:
   1. Returned by routine, type int, an index indicating the day of
      the week (DOW) of the input date, as follows:
      
      DOW Index   Day of the Week
      ---------   ---------------
        -1          Input error
         0          Sunday
         1          Monday
         2          Tuesday
         3          Wednesday
         4          Thursday
         5          Friday
         6          Saturday
         7          Special index for 'Complementary' Day
         8          Special index for 'Leap' Day
      
   NOTES:
   1. The convention is used that the 'Complementary' (365th) day is
      day 1 in month 14. This day belongs to no month and has no DOW
      in the calendar proper, by definition. 
      
   2. The convention is used that the 'Leap' (366th) day is day 1 in
      month 15. This day belongs to no month and has no DOW in the
      calendar proper, by definition. 
      
   3. This routine returns the values 0 through 6 for the DOW's
      Sunday through Saturday, respectively. Thus, the output of 
      this routine is compatible with DOW indexing routines and with
      routines which use DOW indices. Note that the first DOW in the
      Positivist calendar is Monday.
*/

#include "positiv2.h"

int positivist_DOW_index (struct DATE_INFO *date)
{
   int m, d;
   
   if (!valid_date_positivist (date))
      return (-1);
   
   m = date->month;
   d = date->day;
 
   if (m == 14)
      return (7);
      
   if (m == 15)
      return (8);
      
   return (d % 7);      
}

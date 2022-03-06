/* dn2ifdow.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the day of week (DOW) index for a day number in
   the International Fixed Calendar (IFC). 
   
   INPUTS:
   1. year, type int, a year in the IFC calendar. The IFC is intended
      to be a replacement for the Gregorian calendar, so the valid years
      are considered to be 1583 through 32767.
   
   2. n, type int, the number of the day within the year. Valid values
      are 1 through 365 for common years, and 1 through 366 for leap years.
        
   OUTPUTS:
   1. Returned by routine, type int, an integer which is the index for
      the DOW. Values are:
      
      Index   Day of the week
      -----   ---------------
      0       Sunday
      1       Monday
      2       Tuesday
      3       Wednesday
      4       Thursday
      5       Friday
      6       Saturday
      
   NOTES:
   1. This routine returns a value of '-1' for invalid years, that is,
      year prior to 1583. The routine returns '-1' for an invalid value
      of 'n', which is any value less than 1 or greater than 366, and
      366 in a common year.
      
   2. This routine uses the convention that 'Leap Day' is June 29 and
      'Skip Day' is December 29. This routine specifically returns a 
      value of '6' (Saturday) for those days. 'Leap Day' is day number
      169 in leap years. 'Skip Day' is day number 365 in common years
      and 366 in leap years.
      
   3. This routine returns values for DOW index which are compatible
      with the DOW convention used throughout the SCDTL system. The
      indices may be used directly with other SCDTL routines which
      accept a DOW index.

   4. The related routine in this series, 'ifc_date_to_day_number ()',
      may be used to generate day numbers from IFC dates.
*/

#include "ifc_2.h"

int day_number_to_ifc_DOW_index (int year, int n)
{
   int n1, x;
   
   x = -1;
   
   if (year < 1583)
      return (x);
      
   if ((n < 1) || (n > 366))
      return (x);
      
   if ((n == 366) && (!ifc_leap_year (year)))
      return (x);
   
   n1 = n;
   
   if (ifc_leap_year (year))
      {
      if (n1 > 168)
         {
         if (n1 == 169)
            return (6);
         else
            n1--;   
         }
      }

/* 
   At this point, leap years are adjusted by the removal of Leap Day to
   be the same as common years, so common code serves both.
*/ 
  
   if (n1 == 365)
      return (6);
   else
      {
      x = n1 % 7;
      
      if (x == 0)
         x = 7;
         
      x--;   
      }   
 
   return (x);  
}

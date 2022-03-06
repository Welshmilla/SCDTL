/* valdatif.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the International
   Fixed Calendar (IFC) system.

   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing the IFC date to 
      be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, with the following values:
      
      0 = input date is INVALID in IFC system.
      1 = input date is   VALID in IFC system.
      
   NOTES:
   1. To validate dates in the Western calendar system, use the routine
      'valid_date_julian' for Julian dates and 'valid_date_gregorian'
      for Gregorian dates.
      
   2. The input date is a date in the IFC system, not a Western 
      (Julian / Gregorian) system.
      
   3. Valid years in the IFC are integers in the range of 1583 to 32767. 
      In this implementation, the IFC is viewed as a replacement for 
      the Gregorian calendar, so years prior to 1583 are considered to 
      be invalid. Valid months are 1 to 12. Valid days are  1 - 28 for
      all months. In addition, the convention is observed that 'Skip Day'
      is represented as December 29 in all years, and 'Leap Day' is also
      represented as June 29 in leap years. This convention reflects the 
      computational situation, regardless of the name applied to the 
      dates. It should be remembered, of course, that these months were 
      considered to have only 28 days in the actual IFC.
*/

#include "ifc_2.h"

int valid_date_ifc (struct DATE_INFO *date)
{
   int year, month, day;

   year = date->year;
   month = date->month;
   day = date->day;

   if (year < 1583)
      return (0);
      
   if ( (month > 13) || (month < 1) )
      return (0);

   if (day < 1)
      return (0);

   if (day > 29)
      return (0);
     
/* 
   The following code checks for the special cases of 'Skip Day', 
   treated as December 29, and 'Leap Day', treated as June 29.
*/ 
  
   if (day == 29)
      {
      if (month == 13)                   
         return (1);
      else
         {
         if (month == 6)
            {
            if (ifc_leap_year (year))    
               return (1);
            else 
               return (0);   
            }
         else
            return (0);   
         }   
      }

   return (1);   
}

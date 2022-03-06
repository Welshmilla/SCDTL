/* gldamoyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the number of days in a month for a given year
   in the 'Goddess Lunar Calendar' (GLC) system.

   INPUTS:
   1. year, type int, the calendric year in the GLC system. Valid 
      values are 0 through INT_MAX (32767).
   2. month, type int, the month in the GLC system for which the number
      of days is desired. Valid values are 1 through 25.
      
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the 
      specified input month and year. Values for valid inputs are
      29 and 30, 0 for invalid inputs.
   
   NOTES:
   1. This routine is a function in the SCDTL series for the 'GLC',
      the 'Goddess Lunar Calendar'. The GLC is the invention of Peter
      Meyer, who defined the calendar and its rules in the period
      1994-1996. Mr. Meyer did not write this routine, and is not
      responsible for any errors of implementation of the GLC in the
      SCDTL system.
      
      Mr. Meyer can be contacted for further information regarding 
      the GLC and its application area using the following information, 
      current as of 30 June 1997:
      
      Physical address:
      
         54 Cavendish Road 
         London N4 1RS
         England, U.K.
      
      Internet URL : http://serendipity.magnet.ch/
      Mirror site  : http://www.cia.com.au/serendipity/
      e-mail       : serendipity@magnet.ch

   2. This routine returns a value of 0 for invalid values of input 
      year or month.  No other validation is performed, and no warning
      is issued in this case. In particular, note that this routine
      rejects negative values for year as invalid.
*/

#include "glc_2.h"

int glc_days_in_month_for_year (int year, int month)
{
   if ((month < 1) || (month > 25))
      return (0);
      
   if (year < 0)
      return (0);
      
   if (month % 2 == 1)
      return (30);
   else
      {
      if (month == 24)
         {
         if (glc_leap_year (year))
            return (30);
         else
            return (29);   
         }
      else
         return (29);   
      }   
}

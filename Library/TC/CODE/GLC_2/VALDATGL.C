/* valdatgl.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine validates a date in the 'Goddess Lunar Calendar' (GLC) 
   system.
   
   INPUTS:
   1. date, a pointer to a DATE_INFO structure containing the GLC
      date to be validated.
      
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the input 
      date is valid by the rules of the GLC. Values are:
      
      0 = date is NOT valid.
      1 = date IS     valid.
      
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
   
   2. This routine rejects negative year inputs as invalid. The
      GLC as implemented by Mr. Meyer recognizes negative years
      as valid.
*/

#include "glc_2.h"

int valid_date_glc (struct DATE_INFO *date)
{
   int y, m, d;
   
   y = date->year;
   m = date->month;
   d = date->day;
   
   if (y < 0)
      return (0);
      
   if ((m < 1) || (m > 25))
      return (0);
      
   if (d < 1)
      return (0);
      
   if (d > glc_days_in_month_for_year (y, m))
      return (0);
      
   return (1);         
}

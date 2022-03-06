/* gldainmo.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the number of days in a month in the 'Goddess 
   Lunar Calendar' (GLC) system, ignoring leap year changes to 
   the number of days in month 24.

   INPUTS:
   1. month, type int, the month in the GLC for which the number
      of days is desired. Valid values are 1 through 25. 
         
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the input
      month, ignoring the GLC leap year rule. Values returned are
      29 or 30 for valid months, and 0 for invalid months.
      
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
      
   2. This routine returns a value of '0' for invalid input. No other
      validation is performed, and no warning is issued in this case.
      
   3. This routine ignores the year, and hence may return an incorrect
      value for month 24, if a specific year is intended. The routine
      in this series, 'glc_days_in_month_for_year ()' should be used
      where a specific year is intended.
*/

int glc_days_in_month (int month)
{
   if ((month < 1) || (month > 25))
      return (0);
      
   if (month % 2 == 1)
      return (30);
   else
      return (29);
}

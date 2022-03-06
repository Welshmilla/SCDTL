/* glmnthab.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns a standard three-letter abbreviation for the name of the 
   month for a given month number in the 'Goddess Lunar Calendar' 
   (GLC) system.

   INPUTS:
   1. month, type int, the month in the GLC system for which the
      name is desired. Valid values are 1 through 25.
         
   OUTPUTS:
   1. Returned by routine, string, a standard three-character
      abbreviation of the name of the month in the GLC.
      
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
   
   2. This routine returns NULL for invalid month input. No other
      validation is performed, and no warning is issued in this case.
      
   3. If the output of this routine is assigned to a buffer, the 
      area must be large enough to contain the string which is 
      returned, which is 4 characters, including the terminating
      null.
      
   4. The abbreviations are the first three non-space characters 
      of the name of each month. These abbreviations are 'standard' 
      within the SCDTL system, for compatibility with other calendars
      which employ the same abbreviation system. They are not
      defined within the original GLC system.
*/

#include <stdio.h>

char *glc_month_abbreviation (int month)
{
   char *tab [25] = {"ART", "BAS", "CYB", "DUR", "ERI",
                     "FRE", "GAE", "HAT", "IXC", "JUN",
                     "KAL", "LUN", "MAA", "NIS", "OYA", 
                     "PER", "QUA", "RHI", "SAR", "TAR", 
                     "USH", "VEN", "WAK", "XOC", "YEM"};
                     
   if ((month < 1) || (month > 25))
      return (NULL);
      
   return (tab [month - 1]);                     
}

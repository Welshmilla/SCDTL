/* isdt2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts an Islamic calendar date into its corresponding
   Julian Day number.
   
   INPUTS:
   1. date, pointer to DATE_INFO structure containing the Islamic date
      to be converted.

   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number for the
      Islamic date given.
   
   NOTES:
   1. Dates before A.H. 1 Muharram 1 (that is, year 1, month 1, day 1) 
      are invalid, and may return unpredictable results.
      
   2. This routine does not validate the inputs. Use the routine 
      'valid_islamic_date ()' to validate Islamic dates.

   3. This routine uses the 'epoch_start' routine to supply the selected
      starting epoch, either civil or astronomical, for the conversion.
      The header file "islam_1.h" contains the appropriate definitions of
      values.
      
   4. This routine is essentially the one given on page 605 of the 
      "Explanatory Supplement to the Astronomical Almanac",    
*/

#include "islam_2.h"

double islamic_date_to_JD0 (struct DATE_INFO *date)
{
   long y, m, d, jdl, jd0;
 
   jd0 = epoch_start (EPOCH_DEFAULT);
   
   y = (long) date->year;
   m = (long) date->month;
   d = (long) date->day;
   
   jdl = (11L * y + 3L) / 30L + 354L * y + 30L * m - (m - 1L) / 2L 
         + d + jd0 - 385L;
   
   return ( (double) jdl);   
}

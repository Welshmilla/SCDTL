/* rosh_beg.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date for the beginning of Rosh Hashanah in the Jewish 
   calendar system. 

   The day is celebrated on day 1 of the month Tishri, of the Jewish 
   year.

   INPUTS:
   1. am, type int. Assumed to be a year 'Anno Mundi' in the Jewish 
      calendar system. Valid values are 'am' > 0.
   
   OUTPUTS:
   1. returned by routine, a DATE_INFO structure containing the date 
      on which Rosh Hashanah starts for the indicated year.
      
   NOTES:
   1. This routine intercepts years prior to A.M. 1, and sets them to
      the value of '1'. No warning is issued in this case. No other 
      validation is performed.
      
   2. The information for this section is derived from 'The Comprehensive
      Jewish Calendar', Arthur Spier, Behrman House, Inc., New York, NY, 
      1952, ISBN 0-87441-050-9, pages 10-12.
      
   3. Rosh Hashanah is the beginning of the Jewish New Year.
   
   4. This routine returns the DATE of Rosh Hashanah in the Jewish 
      calendar system. It should not be confused with the routine
      'rosh_hashanah ()' in this series, which returns a day count
      for the first of a given year from the beginning of the Jewish
      calendar, and is a utility routine used in calculations.
      
   5. Rosh Hashanah is one of the holidays which is celebrated for
      TWO days, rather than one. The two days are considered as ONE
      long day, for the purposes of observance. This routine returns
      the date of the FIRST of the two calendar days.
*/

#include "dateinfo.h"

struct DATE_INFO rosh_hashanah_begin (int am)
{
   struct DATE_INFO date;

   if (am < 1)
      date.year = 1;
   else   
      date.year = am;
      
   date.month = 1;
   date.day = 1;

   return (date);   
}

/* succ_beg.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date for the beginning of Succoth in the Jewish calendar 
   system. 

   The day is celebrated on day 15 of the month Tishri, of the Jewish 
   year.

   INPUTS:
   1. am, type int. Assumed to be a year 'Anno Mundi' in the Jewish 
      calendar system. Valid values are 'am' > 0.
   
   OUTPUTS:
   1. returned by routine, a DATE_INFO structure containing the date 
      on which Succoth starts for the indicated year.
      
   NOTES:
   1. This routine intercepts years prior to A.M. 1, and sets them to
      the value of '1'. No warning is issued in this case. No other 
      validation is performed.
      
   2. The information for this section is derived from 'The Comprehensive
      Jewish Calendar', Arthur Spier, Behrman House, Inc., New York, NY, 
      1952, ISBN 0-87441-050-9, pages 10-12.
      
   3. Succoth is one of the holidays which is celebrated for TWO days, 
      rather than one. The two days are considered as ONE long day, for 
      the purposes of observance. This routine returns the date of the 
      FIRST of the two calendar days. The 'Succoth Holidays' are days
      15 and 16 of the month of Tishri.
*/

#include "dateinfo.h"

struct DATE_INFO succoth_begin (int am)
{
   struct DATE_INFO date;

   if (am < 1)
      date.year = 1;
   else   
      date.year = am;
      
   date.month = 1;
   date.day = 15;

   return (date);   
}

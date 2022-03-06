/* ham_asar.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date for 'Hamishah Asar' in the Jewish calendar system. 
   This day is also called 'Tu-BiShebat', or the 'New Year of the
   Trees'. It is often called 'Jewish Arbor Day'.

   The day is celebrated on day 15 of the month Shevat, of the Jewish 
   year.

   INPUTS:
   1. am, type int. Assumed to be a year 'Anno Mundi' in the Jewish 
      calendar system. Valid values are 'am' > 0.
   
   OUTPUTS:
   1. returned by routine, a DATE_INFO structure containing the date 
      on which Hamishah Asar falls for the indicated year.
      
   NOTES:
   1. This routine intercepts years prior to A.M. 1, and sets them to
      the value of '1'. No warning is issued in this case. No other 
      validation is performed.
      
   2. The information for this section is derived from 'The Comprehensive
      Jewish Calendar', Arthur Spier, Behrman House, Inc., New York, NY, 
      1952, ISBN 0-87441-050-9, pages 10-12.
      
*/

#include "dateinfo.h"

struct DATE_INFO hamishah_asar (int am)
{
   struct DATE_INFO date;

   if (am < 1)
      date.year = 1;
   else   
      date.year = am;
      
   date.month = 5;
   date.day = 15;

   return (date);   
}

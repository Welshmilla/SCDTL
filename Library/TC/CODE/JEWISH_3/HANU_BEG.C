/* hanu_beg.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date for the beginning of Hanukah in the Jewish 
   calendar system. Hanukah is called the 'Festival of Dedication'.

   The day is celebrated on day 25 of the month Kislev, of the Jewish 
   year.

   INPUTS:
   1. am, type int. Assumed to be a year 'Anno Mundi' in the Jewish 
      calendar system. Valid values are 'am' > 0.
   
   OUTPUTS:
   1. returned by routine, a DATE_INFO structure containing the date 
      on which Hanukah starts for the indicated year.
      
   NOTES:
   1. This routine intercepts years prior to A.M. 1, and sets them to
      the value of '1'. No warning is issued in this case. No other 
      validation is performed.
      
   2. The information for this section is derived from 'The Comprehensive
      Jewish Calendar', Arthur Spier, Behrman House, Inc., New York, NY, 
      1952, ISBN 0-87441-050-9, pages 10-12.
      
   3. Hanukah is not a day, but rather a 'season' of eight days. This
      routine returns the date on which Hanukah begins. The routine
      in this series 'hanukah_end ()' returns the date on which Hanukah
      ends. 
*/

#include "dateinfo.h"

struct DATE_INFO hanukah_begin (int am)
{
   struct DATE_INFO date;

   if (am < 1)
      date.year = 1;
   else   
      date.year = am;
      
   date.month = 3;
   date.day = 25;

   return (date);   
}

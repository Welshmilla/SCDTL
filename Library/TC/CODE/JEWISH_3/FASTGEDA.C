/* fastgeda.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date for the the 'Fast of Gedaliah' in the Jewish 
   calendar system. This day is called 'Tzom Gedaliah'.

   The day is celebrated on day 3 of the month Tishri, of the Jewish 
   year.

   INPUTS:
   1. am, type int. Assumed to be a year 'Anno Mundi' in the Jewish 
      calendar system. Valid values are 'am' > 0.
   
   OUTPUTS:
   1. returned by routine, a DATE_INFO structure containing the date 
      on which the Fast of Gedaliah falls for the indicated year.
      
   NOTES:
   1. This routine intercepts years prior to A.M. 1, and sets them to
      the value of '1'. No warning is issued in this case. No other 
      validation is performed.
      
   2. The information for this section is derived from 'The Comprehensive
      Jewish Calendar', Arthur Spier, Behrman House, Inc., New York, NY, 
      1952, ISBN 0-87441-050-9, pages 10-12.
      
   3. An additional rule of the Jewish calendar specifies that, if
      Tzom Gedaliah should fall on the Sabbath, then the date is 
      postponed until the next day, Sunday.
*/

#include "scdtl_2.h"
#include "jewish_2.h"

struct DATE_INFO fast_of_gedaliah (int am)
{
   int index;
   double jd;
   struct DATE_INFO date;

   if (am < 1)
      date.year = 1;
   else   
      date.year = am;
      
   date.month = 1;
   date.day = 3;

   jd = jewish_date_to_JD0 (&date);
   index = day_of_week_index_JD0 (jd);
   
   if (index == DOW_SATURDAY)
      date.day = 4;

   return (date);   
}

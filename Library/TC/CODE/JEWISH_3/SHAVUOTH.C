/* shavuoth.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date for 'Shavuoth' in the Jewish calendar system. 
   This is called the 'Festival of Weeks'.

   The day is celebrated on day 6 of the month Sivan, of the Jewish 
   year.

   INPUTS:
   1. am, type int. Assumed to be a year 'Anno Mundi' in the Jewish 
      calendar system. Valid values are 'am' > 0.
   
   OUTPUTS:
   1. returned by routine, a DATE_INFO structure containing the date 
      on which Shavuoth falls for the indicated year.
      
   NOTES:
   1. This routine intercepts years prior to A.M. 1, and sets them to
      the value of '1'. No warning is issued in this case. No other 
      validation is performed.
      
   2. The information for this section is derived from 'The Comprehensive
      Jewish Calendar', Arthur Spier, Behrman House, Inc., New York, NY, 
      1952, ISBN 0-87441-050-9, pages 10-12.

   3. The month of Adar is the sixth month in a common year in the
      Jewish calendar. In a Jewish leap year, the month of Adar is named
      'Adar II', and becomes the seventh month, falling after the 
      intercalated month, 'Adar I'. Therefore, the calculation of the 
      month index for all months following the fifth (Shevat) depends 
      upon the year.
      
   4. Shavuoth is one of the days which are considered, for purposes 
      of observance, to be ONE long day, consisting of TWO calendar 
      days. This routine returns the date of the first of the calendar
      days.
*/

#include "scdtl_2.h"
#include "jewish_2.h"

struct DATE_INFO shavuoth (int am)
{
   struct DATE_INFO date;

   if (am < 1)
      date.year = 1;
   else   
      date.year = am;
      
   if (jewish_leap_year (date.year))
      date.month = 10;
   else
      date.month = 9;
      
   date.day = 6;

   return (date);   
}

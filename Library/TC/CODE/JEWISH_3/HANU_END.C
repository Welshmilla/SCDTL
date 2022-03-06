/* hanu_end.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the date for the end of Hanukah in the Jewish calendar system. 
   Hanukah is called the 'Festival of Dedication'.

   The day is celebrated on day 2 or day 3 of the month Tevet, of the 
   Jewish year.
   
   INPUTS:
   1. am, type int. Assumed to be a year 'Anno Mundi' in the Jewish 
      calendar system. Valid values are 'am' > 0.
   
   OUTPUTS:
   1. returned by routine, a DATE_INFO structure containing the date 
      on which Hanukah ends for the indicated year.
      
   NOTES:
   1. This routine intercepts years prior to A.M. 1, and sets them to
      the value of '1'. No warning is issued in this case. No other 
      validation is performed.
      
   2. The information for this section is derived from 'The Comprehensive
      Jewish Calendar', Arthur Spier, Behrman House, Inc., New York, NY, 
      1952, ISBN 0-87441-050-9, pages 10-12.
      
   3. Hanukah is not a day, but rather a 'season' of eight days. This
      routine returns the date on which Hanukah ends. The routine in this 
      series 'hanukah_begin ()' returns the date on which Hanukah begins. 
      
   4. The date upon which the end of Hanukah falls depends upon whether 
      the year is 'deficient' or not. The preceding month, Kislev, has 30 
      days, except in 'deficient' years, in which case it has 29 days. In 
      the case of a 'deficient' year, therefore, the 'missing' day at the 
      end of Kislev causes the eighth day of the period to fall one day 
      later in the following month of Tevet.
*/

#include "jewish_2.h"

struct DATE_INFO hanukah_end (int am)
{
   struct DATE_INFO date;

   if (am < 1)
      date.year = 1;
   else   
      date.year = am;
      
   date.month = 4;
   
   if (jewish_days_in_month (am, 3) == 30)
      date.day = 2;
   else
      date.day = 3;

   return (date);   
}

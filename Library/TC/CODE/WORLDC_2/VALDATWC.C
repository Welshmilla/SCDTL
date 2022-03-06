/* valdatwc.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within The World 
   Calendar (WC) system.

   INPUTS:
   1. date, pointer to a DATE_INFO structure, containing The World 
      Calendar date to be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, with the following values:
      
      0 = input date is INVALID in The World Calendar system.
      1 = input date is   VALID in The World Calendar system.
      
   NOTES:
   1. To validate dates in the Western calendar system, use the routine
      'valid_date_julian' for Julian dates and 'valid_date_gregorian'
      for Gregorian dates.
      
   2. The input date is a date in The World Calendar system, not a 
      Western (Julian / Gregorian) system.
      
   3. Valid years in The World Calendar are integers in the range of
      1583 to 32767. In this implementation, the WC is viewed as a 
      replacement for the Gregorian calendar, so the date range of
      the Gregorian calendar is accepted. Valid months are 1 to 12. 
      Valid days are given by the following table:
      
      Month  Days
      -----  ----
      
      JAN    31
      FEB    30
      MAR    30
      APR    31
      MAY    30
      JUN    30 (31 accepted as representing 'Day L' in leap years)
      JUL    31
      AUG    30
      SEP    30
      OCT    31
      NOV    30
      DEC    30 (31 accepted as representing 'Day Y' in all years)

      Note that we use the convention that 'Day Y' is 31 December and 
      'Day L' is June 31, since this convention reflects the computational
      situation, regardless of the name applied to the dates. It should
      be remembered, of course, that these months were considered to have
      only 30 days in the actual WC.
*/

#include "worldc_2.h"

int valid_date_wc (struct DATE_INFO *date)
{
   int year, month, day;
   int tab [12] = {31, 30, 30, 31, 30, 30, 31, 30, 30, 31, 30, 31};

   year = date->year;
   month = date->month;
   day = date->day;

   if (year < 1583)
      return (0);
      
   if ( (month > 13) || (month < 1) )
      return (0);

   if (day < 1)
      return (0);

   if (wc_leap_year (year))
      tab [5]++;
            
   if (day > tab [month - 1])   
      return (0);   

   return (1);   
}

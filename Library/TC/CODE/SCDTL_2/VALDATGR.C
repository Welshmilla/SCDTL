/* valdatgr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the Gregorian 
   calendar system.

   INPUTS:
   1. d, pointer to a DATE_INFO structure containing the date to 
      be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the date
      is valid according to the rules of the Gregorian calendar 
      system:
      
      0 = input date IS NOT valid in Gregorian calendar system.
      1 = input date IS     valid in Gregorian calendar system.
      
   NOTES:
   1. This routine checks for dates prior to 15 October 1582, and returns
      a value of '0' (invalid) for them. This set of dates includes the
      set of dates in the Julian calendar system, and the set of ten 'lost'
      days from 05 October 1582 through 14 October 1582, which were 
      eliminated in the Gregorian reform. 
      
   2. This routine cannot be used to check proleptic Gregorian dates 
      for validity, since it returns '0' for dates prior to 15 October 1582.
      Use the routines prototyped in the header file, "scdtl_6.h" for
      proleptic applications.
      
   3. To validate dates in the Julian calendar system, use the routine
      'valid_date_julian ()'.
*/

#include "scdtl_2.h"

int valid_date_gregorian (struct DATE_INFO *d)
{
   int year, month, day;
   int days_in_month [12] = {31, 28, 31, 30, 31, 30, 
                             31, 31, 30, 31, 30, 31};

   year = d->year;
   month = d->month;
   day = d->day;

   if (year < 1582)
      return (0);
      
   if ( (year == 1582) && (month < 10) )
      return (0);
      
   if ( (year == 1582) && (month == 10) && (day < 15) )
      return (0);
      
   if ( (month > 12) || (month < 1) )
      return (0);
      
   if ( (day > 31) || (day < 1) )
      return (0);   

   if (month == 2)
      {
      if (gregorian_leap_year (year) )
         days_in_month [1] = 29;
      }

   if (day > days_in_month [month - 1])
      return (0);
   else
      return (1);   
}

/* valdatju.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine determines whether a date is valid within the Julian 
   calendar system. It is proleptic backward, but not forward past
   04 October 1582.

   INPUTS:
   1. d, pointer to a DATE_INFO structure containing the date to 
      be validated.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the input 
      date is valid by the rules of the Julian calendar:
      
      0 = input date IS NOT valid in Julian calendar system.
      1 = input date IS     valid in Julian calendar system.
      
   NOTES:
   1. This routine checks for dates after 04 October 1582, and returns
      a value of '0' (invalid) for them. This set of dates includes the
      set of dates in the Gregorian calendar system, and the set of ten 
      'lost' days from 05 October 1582 through 14 October 1582, which were 
      eliminated in the Gregorian reform.
      
   2. To validate dates in the Gregorian calendar system, use the routine
      in this series, 'valid_date_gregorian ()'.
      
   3. This validation should be used with some caution. It really does only
      two things:
      
      3.1. It rejects dates in the Gregorian calendar system.
      
      3.2. It rejects dates with an incorrect number of days for the
           month given. In this, the routine applies the Julian
           rule of accounting every year evenly divisible by 4 as 
           a leap year.
           
      This routine does not attempt to establish a lower date bound for 
      validations. Dates prior to the establishment of the Julian calendar
      are considered 'valid' by this routine, provided that they do not 
      violate the essential rules of the Julian calendar. In other words,
      the routine is proleptic 'backward', but not 'forward'.
      
      In reality, the Julian calendar was not established with any 
      regularity of usage until A.D. 8 in the areas of Roman occupation 
      using it.
      
      The routine is correct, in the sense that it applies the 'rule' 
      of the Julian calendar, and uses the correct upper date bound.
      
   4. For proleptic calendar applications, use the routines which are
      prototyped in the header file, "scdtl_6.h".   
*/

#include "scdtl_2.h"

int valid_date_julian (struct DATE_INFO *d)
{
   int year, month, day;
   int days_in_month [12] = {31, 28, 31, 30, 31, 30, 
                             31, 31, 30, 31, 30, 31};

   year = d->year;
   month = d->month;
   day = d->day;

   if (year > 1582)
      return (0);
      
   if ( (year == 1582) && (month > 10) )
      return (0);
      
   if ( (year == 1582) && (month == 10) && (day > 4) )
      return (0);
      
   if ( (month > 12) || (month < 1) )
      return (0);
      
   if ( (day > 31) || (day < 1) )
      return (0);   

   if (month == 2)
      {
      if (julian_leap_year (year) )
         days_in_month [1] = 29;
      }

   if (day > days_in_month [month - 1])
      return (0);
   else
      return (1);   
}

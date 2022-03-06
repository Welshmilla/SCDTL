/* baleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Determines whether a given year is a leap year, by the Baha'i faith
   calendar rule.

   INPUTS:
   1. year, type int, a year in the Baha'i system. Valid values are 
      positive integers. 
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the input 
      year is a leap year, by the Baha'i rule:
   
      1 = input year IS     a leap year, by the Baha'i rule.
      0 = input year IS NOT a leap year, by the Baha'i rule.
      
   NOTES:
   1. The input year is assumed to be a year in the Baha'i calendar. 
      I.e., the year is a year 'B.E.', in the Baha'i era.
      
   2. The leap year rule applied by this routine is the Baha'i rule, 
      which effectively states that Baha'i years are leap years whenever
      the corresponding Gregorian year is a leap year. Since the Baha'i 
      year extends from 21 March to 20 March, the intercalary period 
      called 'Ayyam-i-Ha' falls on the dates 26 February to 1 March, and
      thus includes the Gregorian intercalary date of 29 February.
      
      A Baha'i year therefore spans portions of two Gregorian years, with
      the intercalary period occurring in the ending Gregorian year. Thus,
      if the ending Gregorian year is a leap year, the Baha'i year which
      includes it is a leap year. Thus, year Y is a leap year in the Baha'i
      calendar, if year (Y + 1844) is a leap year in the Gregorian calendar.
      
   3. This function is used as a utility by other functions in this
      series.
      
   4. Note that the routine returns '1' or '0', not 'TRUE' and 'FALSE'.
      The intentional return of these values allows dates and tables
      to be incremented by simply arithmetically adding the value 
      returned by this routine.
*/

#include "scdtl_2.h"

int bahai_leap_year (int year)
{
   return (gregorian_leap_year (year + 1844));
}

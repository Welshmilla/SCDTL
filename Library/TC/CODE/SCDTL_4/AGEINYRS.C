/* ageinyrs.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine calculates the age of a person in years, given the birth
   date, as of a second date.
   
   INPUTS:
   1. date1, pointer to a DATE_INFO structure containing the first
      date, typically a birthdate.
   2. date2, pointer to a DATE_INFO structure containing the second
      date, typically an anniversary date or current date.
      
   OUTPUTS:
   1. Returned by routine, the age in years, by the usual rules
      regarding the observance of birthdates in the 'Western' calendar.
      
   NOTES:
   1. The routine does not validate the inputs.
   2. The special case of 'date1' on 29 February in a leap year is 
      handled correctly. If 'date2' falls in a leap year, then the
      anniversary date is regarded as 29 February. If 'date2' occurs 
      in a common year, the anniversary date is regarded as 28 February.
   3. The age is computed as 'unit years completed'. I.e., a person 
      is considered to be 0 years old until the anniversary date of
      his first birth date. The age of children less than one year
      of age is typically quoted in terms of units of months.
   4. The routine assumes that 'date2' occurs later than 'date1'.
      If this convention is not observed, the routine returns age in
      terms of negative years, which respect a sort of backward age 
      count. No validation is performed for this situation, and no
      warning is issued.
   5. The intended application of this routine is for relatively
      modern dates. The routine may be used with negative year
      numbers, using the astronomical convention. In this case,
      the routine may generate an overflow into negative numbers
      if the difference is taken between a positive and a negative 
      year. No warning is issued in this case.
   6. This routine is expressly limited to dates in the 'Western' 
      (Julian and Gregorian) calendar.
*/

#include "scdtl_2.h"

int age_in_years (struct DATE_INFO *date1, struct DATE_INFO *date2)
{
   int age;
   int y1, m1, d1, y2, m2, d2;
   
   y1 = date1->year;
   m1 = date1->month;
   d1 = date1->day;
   y2 = date2->year;
   m2 = date2->month;
   d2 = date2->day;
   
   age = (y2 - y1);
   
   if ((m1 == 2) && (d1 == 29) && (!gregorian_leap_year (y2)))
      d1 = 28;
   
   if (m2 == m1)
      {
      if (d2 < d1)
         age--;
      }
   else
      {
      if (m2 < m1)
         age--;
      }
      
   return (age);      
}

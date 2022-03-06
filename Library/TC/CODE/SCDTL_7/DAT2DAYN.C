/* dat2dayn.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the number of days which have elapsed in the given year, 
   including the given day. This is the cardinal day count for the
   date within the year, or 'day of the year' (DOY).
   
   INPUTS:
   1. d, pointer to a DATE_INFO structure containing the date for 
      which the DOY is desired.
   
   OUTPUTS:
   1. Returned by routine, type int, the DOY for the input date.

   NOTES:
   1. This number is sometimes referred to as the 'Julian day', 
      especially in commercial and business applications. This habit
      should be actively discouraged, since: 
      
      1.1. Proper usage already requires a distinction between the meaning 
      of the term 'Julian', in reference to Julius Caesar as opposed to 
      reference to the father of Joseph Scaliger.
      1.2. The origin of the term is confused and without provenance.
   
   2. Day values are essentially counted from 'January 0'. January 1 is 
      day 1 and February 1 is day 32. December 31 is day 365 in a common
      year, and day 366 in a leap year.
      
   3. This routine does not validate the inputs. This routine operates 
      correctly for valid Gregorian and Julian input dates.  To validate
      Gregorian dates, use the routine 'valid_date_gregorian ()' in this
      series. To validate Julian dates, use the routine in this series
      'valid_date_julian ()'. To work with proleptic dates, use the 
      routines defined in the header file "scdtl_6.h", to convert to 
      valid dates, prior to use as input to this routine.
      
   4. This routine returns '0' for three specific cases:
   
      1. The month is not in range 1-12. This code is not 'validation',
         but rather elementary protection against wild array indices.
         
      2. The year is 1582, the month is 10, and the day is greater 
         than 4, and less than 15. I.e., the non-existent dates 
         05 October 1582 through 14 October 1582 return '0'.
   
      3. The invalid date of 'January 0'. 
      
      A return value of '0' always indicates an input error.
             
   5. This routine returns correct values for the Julian-Gregorian
      transition year of 1582. All months after 9 are treated as special
      cases, and return the day count decremented by the Gregorian offset
      used at that time. E.g., 31 December 1582 returns '355', which is 
      the actual calendric day count length of the year 1582. The routine
      returns '277' for 04 October 1582, and '278' for 15 October 1582. 
      This convention ensures compatibility with the conversions to Julian 
      Day number used throughout this system.
*/

#include "scdtl_2.h"

int date_to_day_number (struct DATE_INFO *date)
{
   int y, m, d, c;
   int tab [12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};

   y = date->year;
   m = date->month;
   d = date->day;

   if ( (m < 1) || (m > 12) )
      return (0);

   c = tab [m - 1] + d;
    
   if (y > 1582)
      {
      if (m > 2)
         return (c + gregorian_leap_year (y) );
      else
         return (c);   
      }
      
   if (y < 1582)
      {
      if (m > 2)
         return (c + julian_leap_year (y) );
      else
         return (c);   
      }   

/* From here down, y = 1582, Julian-Gregorian boundary case */

   if (m < 10)
      {
      if (m > 2)
         return (c + julian_leap_year (y) );
      else
         return (c);   
      }

   if (m == 12)
      return (d + 324);
      
   if (m == 11)
      return (d + 294);

/* From here down, y = 1582, m = 10 */

   if (d < 5)
      return (c);
   else
      {
      if (d > 14)
         return (c - 10);
      }   

/* The case of 05 October 1582 through 14 October 1582 */
            
   return (0);     
}

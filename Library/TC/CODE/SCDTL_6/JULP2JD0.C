/* julp2jd0.c

   +-------------------------------------------+
   |   Copyright (C) 1998 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine converts a Julian proleptic calendar date into the 
   corresponding Julian Day number, expressed as a 'type double'.

   Revised 18 JAN 1998 to change variables 'y0' and 'g4' to
   'type long'. This corrects a bug which caused two's complement
   rollover to negative values of 'y0' for years > 28055 (since
   28055 + 4712 = 32767).

   Revised 20 JAN 1998 to change the value for November in array
   'tab2' from 303 to 304.
      
   INPUTS:
   1. jdate, pointer to a DATE_INFO structure, containing the Julian
      proleptic calendar date to be converted to its corresponding 
      Julian Day number.
      
   OUTPUTS:
   1. Returned by routine, type double, the Julian Day number which
      corresponds to the Julian proleptic calendar date input.
      
   NOTES:
   1. This conversion allows a Julian calendar date to be converted
      to a Julian Day number.
    
   2. This routine does not validate the inputs. The routine intercepts
      years less than -4712, months outside the normal 1-12 range, and 
      days outside the range 1-31, and returns '0.0' for these values.
      To validate Julian calendar dates, use the 'valid_date_julian ()' 
      routine in this series.

   3. For dates which fall before 15 OCT 1582 (JD# 2299161), this routine
      functions simply as a date-to-JD# function, since these dates are
      legitimate Julian dates, and not proleptic Julian dates in the
      Gregorian era. Extending backward in time, the Julian calendar
      reform did not result in 'correct' Julian dating in Rome until
      A.D. 8, due to errors in the implementation of the 'new' leap year
      rule.
*/

#include "dateinfo.h"

double julian_proleptic_to_JD0 (struct DATE_INFO *jdate)
{
   double jd;
   int y, m, d, r4, i;
   
/* 
   'tab1' contains the number of elapsed days prior to each year of a
   4-year Julian cycle of 1461 days. The first year of a 4-year cycle
   is the leap year, since the JD number system starts in -4712, which
   is a leap year according to the Julian rule.
*/
      
   int tab1 [4] = {0, 366, 731, 1096};
   
/*
   'tab2' contains the number of elapsed days prior to each month in a
   common Julian year. If the year is a leap year, the table is 
   incremented for indices > 1 (i.e., February and after).
*/   

   int tab2 [12] = {0, 31, 59, 90, 120, 151, 181,
                    212, 243, 273, 304, 334};
   long jdl, y0, g4;            
               
   y = jdate->year;
   m = jdate->month;
   d = jdate->day;

/* Intercept obviously invalid date values */

   if ( (y < -4712) || (m < 1) || (m > 12) || (d < 1) || (d > 31) )
      return (0.0);
         
/* Start with year -4712 for Julian Day number. */
   
   y0 = (long) y + 4712L;
   
/* 
   'g4' is the number of complete groups of 4 years, each consisting 
   of 1461 days. 'r4' is the remainder, and contains the number of
   complete years (0, 1, 2 or 3) elapsed, in addition to the 4-year 
   groups.
*/
   
   g4 = y0 / 4L;
   r4 = (int) (y0 - (g4 * 4L));
   jdl = 1461L * g4;
   jdl += (long) (tab1 [r4]);
   
/* Increments the table for leap year. */
      
   if ( (y % 4) == 0)
      {
      for (i = 2; i < 12; i++)
          tab2 [i]++;
      }
      
   jdl += (long) (tab2 [m - 1]);
   jdl += (long) (d - 1);
   jd = (double) jdl;
                    
   return (jd);                     
}

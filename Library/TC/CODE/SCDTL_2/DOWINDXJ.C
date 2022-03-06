/* dowindxj.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns an integer from 0 to 6 as an index for the day of the week, 
   for a given Julian Day number.

   INPUTS:
   1. jd0, type double, indicating the Julian Day number. The fractional 
      part of the JD# is assumed to be zero, indicating noon.
      
   OUTPUTS:
   1. Returned by routine, type int, an integer from 0 to 6. Values 
      correspond to days of the weeks as follows:
      
      0 = Sunday
      1 = Monday
      2 = Tuesday
      3 = Wednesday
      4 = Thursday
      5 = Friday
      6 = Saturday

   NOTES:
   1. This idea is occasionally found in the literature. A relatively recent 
      example for C is the article by David Burki, "Date Conversions", in
      C User's Journal, v11, n2, pp 29-34. The Julian Day number, modulo 7, 
      yields a digit from 0 to 6, which can be used as the day-of-week index.
      This function can replace algorithms based upon Zeller's Congruence, 
      which are restricted to Gregorian calendar dates only.
      
   2. This function and the 'day_of_week_index ()' function return values
      with the same correspondence values, so both may be used with the 
      'day_of_week_name ()' function and any other function assuming the
      given correspondence.  
*/

int day_of_week_index_JD0 (double jd0)
{
   long j;
   int index; 
   
   j = (long) jd0;
   index = (int) ((j % 7L) + 1);
   
   if (index == 7)
      index = 0;
   
   return index;
}

/* jdtmpart.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the 'time' portion of a Julian Day number expressed as a type
   double, as a fractional displacement from zero (noon).
  
   INPUTS:
   1. jd, type double, the 'raw' Julian Day number with (possibly) 
   non-zero fractional part, indicating that a time of day (other than 
   noon) may be carried.
   
   OUTPUTS:
   1. Returned by routine, type double, the fractional displacement value,
      in the range of -0.5 to +0.49999... The value indicates the fractional
      part of one day, displaced from zero (noon) carried in the 'raw'
      JD number.
      
   NOTES:
   1. The Julian Day starts at noon. A fractional part of zero indicates
      noon of the indicated day. Therefore, for a given day N, a JD number 
      of N.0 indicates noon, (N-1).5 indicates midnight, and N.5 indicates
      midnight of the following day, (N+1). E.g., this function returns:
      
      Raw JD number value  Function returns
      -------------------  -----------------
      
      midnight (99.5)         -0.5
      6 a.m.   (99.75)        -0.25
      9 a.m.   (99.875)       -0.125
      noon     (100.0)         0.0
      3 p.m.   (100.125)      +0.125
      6 p.m.   (100.25)       +0.25
           
   2. Use function 'JD_date_part ()' to obtain the date portion of the 
      JD number.
      
   3. The output of this function can be used by the 'fraction_to_time ()'
      function to obtain a TIME_INFO time of day.   
*/

double JD_time_part (double jd)
{
   double frac, jd0;
   long jdl;
   
   jdl = (long) jd;
   jd0 = (double) jdl;
   frac = jd - jd0;
   
   if (frac >= 0.5)
      frac -= 1.0;
      
   return (frac);   
}

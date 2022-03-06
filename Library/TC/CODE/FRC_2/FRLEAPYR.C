/* frleapyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Determines whether a given year is a leap year, by the French
   Revolutionary calendar (FRC) rule.

   INPUTS:
   1. year, type int, a year in the FRC system. Valid values are 
      positive and negative integers. The actual historical range
      of validity is 1 to 14.
   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the input 
      year is a leap year, by the FRC rule:
   
      1 = input year IS     a leap year, by the FRC rule.
      0 = input year IS NOT a leap year, by the FRC rule.
      
   NOTES:
   1. The input year is assumed to be a year in the FRC. I.e., valid
      values are 1 through 14.
      
   2. The leap year rule applied by this routine is the FRC rule, which 
      states that a year IS a leap year if the remainder, after division 
      by 4, is equal to 3. That is, the leap years are An III (1795), 
      VII (1799), and so on. Note that this rule is, in effect, the older
      Julian calendar rule, with an offset of +3 (or -1) years. The FRC
      system, then, is as accurate as the Julian calendar, with regard to
      keeping pace with the actual length of the solar year.
   
   3. While use of this routine is strictly accurate only for years
      1 to 14, it may used to apply the FRC leap year rule outside
      this range, since the routine does not enforce the year range. 
      Thus, the routine is more general, and can be used for FRC 
      proleptic calendar applications. 
   
   4. This function is used as a utility by other functions in this
      series.
      
   5. Note that the routine returns '1' or '0'. The return of these 
      values allows dates and tables to be incremented by simply 
      arithmetically adding the value returned by this routine.
*/

int frc_leap_year (int year)
{
   if ( (year % 4) == 3)
      return (1);
   else
      return (0);
}

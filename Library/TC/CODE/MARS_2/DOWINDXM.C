/* dowindxm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns an integer from 0 to 6 as an index for the day of the
   week, for a given Martian Day number.

   INPUTS:
   1. md0, double, indicating the Martian Day number. The fractional part
      of the MD# is assumed to be zero, indicating noon.

   OUTPUTS:
   1. Return value of the function, int, an integer from 0 to 6.
      Values correspond to days of the weeks as follows:

      0 = Sunday
      1 = Monday
      2 = Tuesday
      3 = Wednesday
      4 = Thursday
      5 = Friday
      6 = Saturday

   NOTES:
   1. This function returns the same values for the same DOW's as the
      'day_of_week_index_JD0 ()' function for the Terran Western calendar.
      Thus, a value '0' means 'Sunday' in both systems, and functions
      returning DOW names, such as 'day_of_week_name ()', can use the
      output of either function.

*/

int day_of_week_index_MD0 (double md0)
{
   long mdl;
   int index; 

   mdl = (long) md0;

   index = (int) (mdl % 7L);   /* Sun - Fri = 1 - 6, Sat = 0 */

   if (index == 0)             /* Change Sat to 7 */
      index = 7;

   index--;                    /* Re-map range from 1 - 7 to 0 - 6 */

   return (index);
}

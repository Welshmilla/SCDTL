/* lengthyr.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
    
   This routine returns the length of the year, in days, given the 
   Jewish year number, Anno Mundi. 
   
   INPUTS:
   1. am, type int, the year 'Anno Mundi' in the Jewish calendar system.
      Valid values are 'am' > 0.
   
   OUTPUTS:
   1. Returned by routine, type int, the number of days in the year.
      There are only 6 legitimate values possible:
      
                    Deficient   Regular   Excessive
                    ---------   -------   ---------
      Common year      353        354       355
      Leap year        383        384       385
   
      The routine returns '0' for values of Tishri 1 which are
      invalid combinations.
      
   NOTES:
   1. The routine intercepts negative values for 'am', and sets them
      to the absolute value. No warning is issued in this case.
      
   2. The routine intercepts the value of '0' for 'am', and sets it
      to '1' as the smallest valid value. No warning is issued in this
      case, and no other validation is performed. 

   3. The routine works essentially by looking at the day of the week
      for Tishri 1 for the year in question, and for the following year.
      This method is the one which is used by traditional calculation.
      Correctly performed, the calculations for Rosh Hashanah can only
      result in certain specific day values, and certain specific 
      relationships between the two days for the two other years. 
      
      The valid possibilities are expressed in the tables. The entries
      containing '0' are those which are disallowed by the dehiyyot,
      or rules of postponement. The disallowed values are, in effect,
      mathematical consequences of the application of the dehiyyot
      to the calender.
      
      Once the days of the week are established for the year and the 
      following year, it is computationally much simpler (and faster)
      to simply express these complex relationships via a table.
      
   4. This routine is the last of three critical utilities in Jewish 
      calendar applications. In order to determine the structure of 
      a given month or year in the Jewish calendar, the essential 
      steps are:
      
      1. Determine the Molad Tishri for the year.
      2. Determine Rosh Hashanah for the year, using the dehiyyot.
      3. Determine the length of the year.
      
      Given the length of the year, we know how many months it has,
      and the exact number of days in each month, since we may deduce
      this structure from its identity as a common/leap year, and as a
      deficient/regular/excessive year. The day of Rosh Hashanah allows 
      us to fix the calendar for the year on a given day of the week, 
      which is the other required piece of information.
*/

#include "jewish_2.h"

int length_of_year (int am)
{
   int yr, index_y, index_yp1;
   
   int common_tab [6] [6] = {{  0, 0,   0, 353, 0, 355},
                             {  0, 0,   0,   0, 0,   0},
                             {355, 0,   0,   0, 0, 353},
                             {354, 0,   0,   0, 0,   0},
                             {  0, 0,   0,   0, 0,   0},
                             {  0, 0, 354, 355, 0,   0}};
                             
   int leap_tab [6] [6] = {{385, 0,   0,   0, 0, 383},
                           {  0, 0,   0,   0, 0,   0},
                           {383, 0, 385,   0, 0,   0},
                           {  0, 0, 384,   0, 0,   0},
                           {  0, 0,   0,   0, 0,   0},
                           {  0, 0,   0, 383, 0, 385}}; 
                           
   struct LUNATION tm, rh;
   
   yr = am;
   
   if (yr < 0)
      yr = -yr;

   if (yr == 0)
      yr = 1;
      
   tm = molad_tishri (yr);
   rh = postponement (yr, &tm);
   index_y = rh.days;
   
   tm = molad_tishri (yr + 1);
   rh = postponement ((yr + 1), &tm);
   index_yp1 = rh.days;
   
   if (jewish_common_year (yr))
      return (common_tab [index_y] [index_yp1]);
   else
      return (leap_tab [index_y] [index_yp1]);
}

/* mayrtype.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   This routine returns the year type of a given year in the
   Martian calendar. Year type is defined according to the 14
   types of year possible in the Martian calendar.

   INPUTS:
   1. year, type int, the year for which the year type is desired.
      This routine accepts dates in the range of 1 to INT_MAX (32767
      for 16-bit integer).
      
   OUTPUTS:
   1. Returned by routine, type int, the year type for the input year.
      Valid return values are 1 through 14. See notes below for the
      meanings of each value.

   NOTES:
   1. The classification system for these 14 types assigns a 
      type number to a year, as follows:

                  -Year Class- 
       DOW        Common  Leap
       ---------  ------  ----
       Sunday        1      8 
       Monday        2      9 
       Tuesday       3     10 
       Wednesday     4     11 
       Thursday      5     12 
       Friday        6     13 
       Saturday      7     14 
       
   This system is based on that used for the Western calendar, which
   is common and general, if not completely standard. Many almanacs use
   it, and it is logically consistent with the order of the DOW (Sunday
   through Saturday).
   
   2. The date A.M. 1/1/1 in the Martian calendar is simply DEFINED
      as being a Sunday. DOW's on Mars do not synchronize with DOW's 
      on Earth, since the lengths of the days of the two planets are 
      not the same. Hence, any DOW may be assigned to the epoch date.
      This assignment is made to be Sunday, the traditional historical 
      first day of the week.
      
      The MEANING of the index numbers is preserved. An index of '0'
      means 'Sunday' for both Terran and Martian systems.
*/

#include "mars_2.h"

int martian_year_type (int year)
{
   int index;
   double md0;
   struct DATE_INFO date;

   date = make_date (year, 1, 1);
   md0 = martian_date_to_MD0 (&date);
   index = day_of_week_index_MD0 (md0) + 1;

   if (martian_leap_year (year))
      index += 7;

   return (index);
}

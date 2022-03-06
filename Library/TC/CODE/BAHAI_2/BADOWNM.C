/* badownm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the day of the week in the Baha'i calendar, 
   for a given numeric index.
     
   INPUTS:
   1. day_index, integer value coding the day of the week, as follows:
     
   day_index   English name   Baha'i name (Arabic)   Meaning
   ---------   ------------   --------------------   ------------
        
      0           Sunday         Jamal                  Beauty
      1           Monday         Kamal                  Perfection
      2           Tuesday        Fidal                  Grace
      3           Wednesday      Idal                   Justice
      4           Thursday       Istijlal               Majesty
      5           Friday         Istiqlal               Independence
      6           Saturday       Jalal                  Glory

   OUTPUTS:
   1. return value, string containing the name of the day of the week
      which corresponds to the input index.

   NOTES:
   1. Returns NULL for indices outside the valid range of 0 - 6.
   
   2. Use the function 'day_of_week_index' to obtain the index for a 
      given date in the Gregorian calendar system. Use the function 
      'day_of_week_index_JD0' to obtain the same index for a date in the
      Julian or Gregorian calendar systems. For the purposes of the
      Baha'i calendar, either will work, since the Baha'i calendar is
      not defined for dates prior to 21 March 1844.
      
   3. Sufficient space must be allocated in the calling routine to hold the
      string returned by this function. The longest day name contains 8 
      characters, so the allocated area must allow for 9 characters, 
      including the terminating null.
      
   4. Note that the Baha'i week begins with Saturday as the first day 
      of the week.
      
   5. Information provided by Ms. Lynne Prochnow of the Baha'i National
      Center, Research Office, Wilmette, IL, in a letter of 3 March 1995.
*/

#include <stdio.h>

char *bahai_day_of_week_name (int day_index)
{
   char *DOW_table [7] = {"Jamal", "Kamal", "Fidal", "Idal",
                          "Istijlal", "Istiqlal", "Jalal"};

   if (day_index < 0 || day_index > 6)
      return (NULL);

   return DOW_table [day_index];
}

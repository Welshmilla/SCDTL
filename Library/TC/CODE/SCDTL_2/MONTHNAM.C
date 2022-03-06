/* monthnam.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the month of the year for an integer in the range
   of 1 to 12 representing the month number. The month name is in English.
   The Western (Julian and Gregorian) calendar is assumed.

   INPUTS:
   1. month_index, integer representing the month, as:
   
       1 = January    5 = May           9 = September
       2 = February   6 = June         10 = October
       3 = March      7 = July         11 = November
       4 = April      8 = August       12 = December
      
   OUTPUTS:
   1. Returned by routine, string, which is the corresponding name 
      for the month number.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 12 range.
   
   2. An output area intended to contain the value returned by this
      routine must be large enough to hold the longest string which 
      can be returned, which is 10 characters, including the terminating
      null.
*/

#include <stdio.h>

char *month_name (int month_index)
{
   char *month_table [12] = {"January", "February", "March", "April",
                             "May", "June", "July", "August", "September",
                             "October", "November", "December"
                            };

   if ( (month_index < 1) || (month_index > 12) )
      return (NULL);

   return (month_table [month_index - 1]);
}

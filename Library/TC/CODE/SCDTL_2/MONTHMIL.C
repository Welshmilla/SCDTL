/* monthmil.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the abbreviated military name of the month of the year from 
   an integer in the range of 1 to 12 representing the month number.

   INPUTS:
   1. month_index, integer representing the month, as:
   
       1 = January  (JAN)  5 = May    (MAY)     9 = September (SEP)
       2 = February (FEB)  6 = June   (JUN)    10 = October   (OCT)
       3 = March    (MAR)  7 = July   (JUL)    11 = November  (NOV)
       4 = April    (APR)  8 = August (AUG)    12 = December  (DEC)
      
   OUTPUTS:
   1. Returned by routine, string, which is the corresponding name for 
      the month number. The string has a fixed length of 3 characters, 
      plus the terminating null, for a total of 4 characters.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 12 range.
*/

#include <stdio.h>

char *month_name_military (int month_index)
{
   char *month_table [12] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", 
                             "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"
                            };

   if ( (month_index < 1) || (month_index > 12) )
      return (NULL);

   return (month_table [month_index - 1]);
}

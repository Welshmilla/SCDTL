/* inmnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the Indian month of the year for an integer in the 
   range of 1 to 12 representing the month number. The month name returned
   is the ASCII English version. 
   
   

   INPUTS:
   1. month_index, integer representing the month, as:
   
       1 = Caitra     5 = Sravana       9 = Agrahayana
       2 = Vaisakha   6 = Bhadra       10 = Pausa  
       3 = Jyaistha   7 = Asvina       11 = Magha         
       4 = Asadha     8 = Kartika      12 = Phalguna      
      
   OUTPUTS:
   1. return value, string, which is the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 12 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 11 characters 
      in length, including the terminating null.
      
   3. The names of the months are taken from the list supplied in the
      'Explanatory Supplement to the Astronomical Almanac', Chapter 12,
      page 592. Slightly different names are used by different authors,
      owing to variations in dialect, translation, etc. 

   4. The 'month_index' may be used 'straight' as an input into the
      routine, since the index is internally adjusted to base array
      indexing on zero.
      
   5. These names are the names of the months used in the Indian civil 
      calendar, not the names used in the Indian religious calendar(s).   
      Note that the civil calendar borrows heavily from the several
      traditional calendars for names, as well as structures and concepts.
*/

#include <stdio.h>

char *indian_month_name (int month_index)
{
   char *month_table [12] = {"Caitra", "Vaisakha", "Jyaistha", "Asadha",
                             "Sravana", "Bhadra", "Asvina", "Kartika", 
                             "Agrahayana", "Pausa", "Magha", "Phalguna"};

   if ( (month_index < 1) || (month_index > 12) )
      return (NULL);

   return (month_table [month_index - 1]);
}

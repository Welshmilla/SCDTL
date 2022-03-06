/* egmnthne.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the ancient Egyptian month of the year for an 
   integer in the range of 1 to 13, representing the month number. The 
   month name is given in ASCII characters.
   
   The name returned is the 'early' name, dating from before the time
   of the twenty-fifth dynasty, when the months were distinguished
   as being the first, second, third or fourth month of one of the
   seasons.
   
   INPUTS:
   1. month_index, integer representing the month, as:
   
       1 = Akhet I    5 = Peret I       9 = Shemu I   13 = Epagomena  
       2 = Akhet II   6 = Peret II     10 = Shemu II
       3 = Akhet III  7 = Peret III    11 = Shemu III     
       4 = Akhet IV   8 = Peret IV     12 = Shemu IV      
      
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 13 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 10 characters 
      in length, including the terminating null.
      
   3. The names of the months are taken from the list supplied in Otto
      Neugebauer, "A History of Ancient Mathematical Astronomy", Part 2,
      Springer-Verlag, New York, 1975, page 560. The names are stated
      as referring to an entirely agricultural origin, as follows:
      
      'akhet' = inundation
      'peret' = emergence (of the fields from water)
      'shemu' = dryness
   
      O. L. Harvey, "Calendar Conversions by Way of the Julian Day Number", 
      American Philosophical Society, Philadelphia, 1983, page 25, gives
      the correspondence:
      
      'akhit' = flood
      'perit' = winter
      'shemu' = summer

      The selection of vowels for rendering Egyptian is a matter of 
      informed choice. The translation in this case is less helpful.
      
   4. The ancient Egyptian calendar consisted of 12 months of 30 days,
      and an epagomenal period of 5 days, to make a total of 365 days.
      The epagomenal period is here treated as a thirteenth 'month'. The
      name 'Epagomena' refers to the identity of this period, and is not
      intended to represent the 'name' of this period in Egyptian.
      
   5. The 'late' month names are returned by the routine in this series,
      'egyptian_month_name_late ()'. The Greek or Coptic names are 
      returned by the routine 'egyptian_month_name_greek ()'.
*/

#include <stdio.h>

char *egyptian_month_name_early (int month_index)
{
   char *month_table [13] = {"Akhet I", "Akhet II", "Akhet III", "Akhet IV",
                             "Peret I", "Peret II", "Peret III", "Peret IV", 
                             "Shemu I", "Shemu II", "Shemu III", "Shemu IV", 
                             "Epagomena"};

   if ( (month_index < 1) || (month_index > 13) )
      return (NULL);

   return (month_table [month_index - 1]);
}

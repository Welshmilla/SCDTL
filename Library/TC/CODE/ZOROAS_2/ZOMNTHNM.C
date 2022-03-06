/* zomnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the Zoroastrian calendar month of the year for an 
   integer in the range of 1 to 13, representing the month number. The 
   month name is given in ASCII characters.
   
   The epagomenal period of 5 days at the end of the year is treated as
   a 13th month. The Zoroastrian calendar itself does NOT give a name to 
   the epagomenal days as a group, so the term 'Epagomena' is supplied 
   here solely for consistency with the month indexing scheme.
   
   INPUTS:
   1. month_index, type int, representing the month, as:
   
       1 = Furvurdeen    5 = Amerdad       9 = Adur      
       2 = Ardibehest    6 = Sherever     10 = Deh    
       3 = Khordad       7 = Moher        11 = Bahman        
       4 = Tir           8 = Aban         12 = Aspendadmad   
                                          13 = Epagomena

      The names supplied by al-Biruni in his "Vestiges of the Past", 
      A.D. 1000, translated by C. Edward Sachau, 1879, page 52, are 
      slightly different, and may be substituted here:
      
      1 Farwardin Mah      7 Mirh Mah
      2 Ardibahisht Mah    8 Aban Mah
      3 Khurdadh Mah       9 Adhar Mah
      4 Tir Mah           10 Dai Mah
      5 Murdadh Mah       11 Bahman Mah
      6 Sharewar Mah      12 Isfandarmadh Mah

   The term 'Mah' means 'month', and may be omitted.
         
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 13 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 12 characters 
      in length, including the terminating null.
      
   3. The names of the months are taken from the list supplied by Frank 
      Parise in "The Book of Calendars", page 96.
      
   4. The Zoroastrian calendar consists of a vague year of 365 days,
      containing 12 months of 30 days, and an epagomenal period of
      5 days. No intercalary days occur. 
      
   5. Note that the DAYS of the Zoroastrian month are named, as are
      each of the days of the epagomenal period.   
*/

#include <stdio.h>

char *zoroaster_month_name (int month_index)
{
   char *month_table [13] = {"Furvurdeen", "Ardibehest", "Khordad", "Tir",
                             "Amerdad", "Sherever", "Moher", "Aban", 
                             "Adur", "Deh", "Bahman", "Aspendadmad",
                             "Epagomena"};

   if ( (month_index < 1) || (month_index > 13) )
      return (NULL);

   return (month_table [month_index - 1]);
}

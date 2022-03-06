/* pmmnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the Persian mobile calendar month of the year 
   for an integer in the range of 1 to 13, representing the month number. 
   The month name is given in ASCII characters.
   
   The epagomenal period of 5 days at the end of the year is treated as
   a 9th month. The epagomenal days, as a group, are given several
   different names. The al-Biruni text identifies them variously as
   "Fanji", "Panji", "Andargah", arabized "Andarjah", "Almasruka" and
   "Almustaraka". Here, we use the first term, "Fanji". It should be 
   noted that the epagomenal days each had separate names. Of these names,
   al-Biruni states, "These names I never read in two books, nor heard
   them from two men, in the same way..." (page 53). On page 54 of the
   text, these names are given, "from the geometrician 'Abu-alhasan
   Adharkhura, the son of Yazdankhasis, in this form":
   
   1 Ahunavaiti
   2 Ustavaiti
   3 Spentamainyu
   4 Vohukhshathra
   5 Vahistoisti
   
   INPUTS:
   1. month_index, integer in the range 1 to 13, representing the month.
      There are 12 months of 30 days, and an epagomenal period of 5 days,
      which occurs between the 8th and 9th months. This epagomenal period
      is considered to be a ninth month, and the ninth month is considered
      to be the tenth month, etc.
         
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the month
      number.
   
   2. The names are those supplied by the author, al-Biruni in his work, 
      "Vestiges of the Past", A.D. 1000, translated by C. Edward Sachau, 
      1879, page 52, as the names of the 'months of the Persians'.

      Month    Month   
      Number   Index   Month Name
      ------   -----   -------------
      
        1        1     Farwardin Mah          
        2        2     Ardibahisht Mah        
        3        3     Khurdadh Mah           
        4        4     Tir Mah                
        5        5     Murdadh Mah            
        6        6     Sharewar Mah           
        7        7     Mirh Mah         
        8        8     Aban Mah         
        -        9     Fanji (Epagomena)
        9       10     Adhar Mah        
       10       11     Dai Mah          
       11       12     Bahman Mah       
       12       13     Isfandarmadh Mah 
      
   The term 'Mah' means 'month', and may be omitted.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 13 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 13 characters 
      in length, including the terminating null.
*/

#include <stdio.h>

char *persim_month_name (int month_index)
{
   char *month_table [13] = {"Farwardin", "Ardibahisht", "Khurdadh", 
                             "Tir", "Murdadh", "Shahrewar", "Mihr", 
                             "Aban", "Fanji", "Adhar", "Dai", 
                             "Bahman", "Isfandarmadh"};

   if ( (month_index < 1) || (month_index > 13) )
      return (NULL);

   return (month_table [month_index - 1]);
}

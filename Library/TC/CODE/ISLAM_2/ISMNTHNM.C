/* ismnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the Islamic month of the year for an integer in the 
   range of 1 to 12 representing the month number. The month name is in 
   English.

   INPUTS:
   1. month_index, integer representing the month, as:
   
       1 = Muharram   5 = Jumada I      9 = Ramadan  
       2 = Safar      6 = Jumada II    10 = Shawwal
       3 = Rabi'a I   7 = Rajab        11 = Dhu al-Q'adah
       4 = Rabi'a II  8 = Sha'ban      12 = Dhu al-Hijjah
      
   OUTPUTS:
   1. return value, string, which is the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 12 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 14 characters 
      in length, including the terminating null.
      
   3. The names of the months are taken from the list supplied in the
      'Explanatory Supplement to the Astronomical Almanac', Chapter 12,
      page 590. Slightly different names are used by different authors,
      owing to variations in dialect, translation, etc. Ilyas, in his
      'A Modern Guide to Astronomical Calculations of Islamic Calendar,
      Times and Qibla', page 81, uses the following names, for example:
      
       1 = Muharram      5 = Jamada Alula       9 = Ramadhan  
       2 = Safar         6 = Jamada Athaniah   10 = Shawwal
       3 = Rabi-ul-Awal  7 = Rajab             11 = Thul Qi'dah
       4 = Rabi Athani   8 = Sha baan          12 = Thul Hijjah
       
       The possible variation in spelling which can occur is illustrated
       by the fact that on the very same page, the alternate spelling 
       'Rabiul Awal' is found, and two lines below, two different spellings,
       'Shaabaan' and 'Shaaban' are even found on the same line.
       
       The names, therefore, should not be taken as authoritative, since
       there is considerable variation in translation to English. The 
       variations are not so great as to prevent misunderstanding, and
       are certainly less difficult to correlate than month names in two
       Western languages. The Italian 'Giugno' and 'Luglio', as two 
       examples, are 'June' and 'July' in English.
*/

#include <stdio.h>

char *islamic_month_name (int month_index)
{
   char *month_table [12] = {"Muharram", "Safar", "Rabi'a I", "Rabi'a II",
                             "Jumada I", "Jumada II", "Rajab", "Sha'ban", 
                             "Ramadan", "Shawwal", "Dhu al-Q'adah", 
                             "Dhu al-Hijjah"
                            };

   if ( (month_index < 1) || (month_index > 12) )
      return (NULL);

   return (month_table [month_index - 1]);
}

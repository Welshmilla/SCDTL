/* symnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the Syrian calendar month of the year for an 
   integer in the range of 1 to 12, representing the month number. 
   The month name is given in ASCII characters.

   We use here the Anglicized forms of the names given by al-Biruni,
   in the translation of the "Alathar Albakiya 'an-il-Kurun Alkhaliya", 
   which C. Edward Sachau titles "The Chronology of Ancient Nations",
   page 70, in the London, 1879 edition.
   
   INPUTS:
   1. month_index, type int, representing the month, as:
   
       1 = Tishrin kedim   5 = Shebat      9 = Haziran   
       2 = Tishrin hrai    6 = Adhar      10 = Tammuz 
       3 = Kanun kedim     7 = Nisan      11 = Abh           
       4 = Kanun hrai      8 = Iyar       12 = Ilul

   In his work, al-Biruni notes, "The words 'Kedim' (primus) and 'Hrai'
   (postremus) have been translated into Arabic,...". That is, 'kedim'
   may be taken to mean 'first' and 'hrai' may be taken to mean 'last',
   or 'second'.
      
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for values of month outside the 1 - 12 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 14 characters 
      in length, including the terminating null.
*/

#include <stdio.h>

char *syrian_month_name (int month_index)
{
   char *month_table [12] = {"Tishrin kedim", "Tishrin hrai", 
                             "Kanun kedim", "Kanun hrai", "Shebat", 
                             "Adhar", "Nisan", "Iyar", "Haziran", 
                             "Tammuz", "Abh", "Ilul"};

   if ( (month_index < 1) || (month_index > 12) )
      return (NULL);

   return (month_table [month_index - 1]);
}

/* pomnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the name of the month in the Positivist calendar.
   
   INPUTS:
   1. month, type int, the month index in the Positivist calendar.
      Valid values are 1 through 13. Note that the convention of using
      values 14 and 15 for the 'extra' days does not apply to this 
      routine, which is only concerned with the names of the 13 months
      in the original calendar. Note that month indices are used
      'straight'. Month index 1 corresponds to the first month, etc.
      
   OUTPUTS:
   1. Returned by routine, string, containing the name of the month
      corresponding to the input month index. In the Positivist system,
      each month represents a specific historical era of art, science
      or social organization. The month names chosen are those belonging
      to individuals (in the literary sense) who are, in Comte's opinion,
      the best representation of the sense of the particular historical 
      period. Values are:
      
      Month
      Index   Month Name    Historical Era
      -----  -----------    -----------------
        1    Moses          Initial Theocracy
        2    Homer          Ancient Poetry
        3    Aristotle      Ancient Philosophy
        4    Archimedes     Ancient Science
        5    Caesar         Military Civilization
        6    Saint Paul     Catholicism
        7    Charlemagne    Feudal Civilization
        8    Dante          Modern Epic Poetry
        9    Gutenberg      Modern Industry
       10    Shakespeare    Modern Drama
       11    Descartes      Modern Philosophy
       12    Frederic II    Modern Policy
       13    Bichat         Modern Science
        
   NOTES:
   1. If the output of this routine is assigned to a buffer, the 
      area assigned must be large to hold the longest string returned, 
      which is 12 characters, including the terminating null.
      
   2. Applications using this routine should be careful to note that
      the name of the twelfth month unfortunately includes a trailing 
      Roman numeral. Hence, the use of Roman numerals as part of a
      date formatting scheme may be confused.
      
   3. This routine returns NULL for invalid month numbers. No other 
      validation is performed, and no warning is issued in this case.
*/

#include <stdio.h>

char *positivist_month_name (int month)
{
   char *tab1 [13] = {"Moses", "Homer", "Aristotle", "Archimedes", 
                      "Caesar", "Saint Paul", "Charlemagne", "Dante",
                      "Gutenberg", "Shakespeare", "Descartes", 
                      "Frederic II", "Bichat"};
                      
   if (month < 1)
      return (NULL);
      
   if (month > 13)
      return (NULL);
      
   return (tab1 [month - 1]);                         
}

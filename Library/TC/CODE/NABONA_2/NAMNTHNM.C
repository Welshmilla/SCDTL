/* namnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the Babylonian calendar month of the year for an 
   integer in the range of 1 to 12, representing the month number. The 
   month name is given in ASCII characters.

   There is no good evidence for the names of the month used in the 
   Nabonassar Era Egyptian mobile calendar. It was closely associated 
   with the Babylonian calendar, so the use of the Babylonian month 
   names is likely. Local month names may have been employed, as well, 
   since the calendar was used over a large geographical area for
   a large period of time.
   
   INPUTS:
   1. month_index, integer representing the month, as:
   
       1 = Nisanu     5 = Abu           9 = Kislimu   
       2 = Aiaru      6 = Ululu        10 = Tebetu 
       3 = Simanu     7 = Tashritu     11 = Shabatu       
       4 = Duzu       8 = Arahsamnu    12 = Addaru        
      
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 12 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 10 characters 
      in length, including the terminating null.
      
   3. The names of the months are taken from the list supplied by Frank 
      Parise in "The Book of Calendars", page 3.
      
   4. The Babylonian calendar was lunar, and consisted of 12 months of 
      29 or 30 days. Intercalation of months was practiced to keep the
      year in line with the solar year. Intercalated months in spring 
      consisted of 29 days, and intercalated months in autumn consisted
      of 30 days. Intercalation was arbitrary.
      
   5. These names are a 'best guess' for a set of month names for the
      Nabonassar Era Egyptian mobile calendar.   
*/

#include <stdio.h>

char *nabonassar_month_name (int month_index)
{
   char *month_table [12] = {"Nisanu", "Aiaru", "Simanu", "Duzu",
                             "Abu", "Ululu", "Tashritu", "Arahsamnu", 
                             "Kislimu", "Tebetu", "Shabatu", "Addaru"};

   if ( (month_index < 1) || (month_index > 12) )
      return (NULL);

   return (month_table [month_index - 1]);
}

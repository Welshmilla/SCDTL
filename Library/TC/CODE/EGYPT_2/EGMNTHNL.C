/* egmnthnl.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the ancient Egyptian month of the year for an 
   integer in the range of 1 to 13, representing the month number. The 
   month name is given in ASCII characters.
   
   The name returned is the 'late' name, dating from roughly the time
   of the twenty-fifth dynasty, by which point the months had acquired
   names which were based upon significant religious festivals.
   
   INPUTS:
   1. month_index, integer representing the month, as:
   
       1 = Thout      5 = Tobe          9 = Pashons   13 = Epagomena  
       2 = Paape      6 = Mshir        10 = Paone  
       3 = Hator      7 = Parmhat      11 = Epep          
       4 = Kiahk      8 = Parmute      12 = Mesore        
      
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 13 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 10 characters 
      in length, including the terminating null.
      
   3. The names of the months are taken from the list supplied in O. L.
      Harvey, "Calendar Conversions by Way of the Julian Day Number", 
      American Philosophical Society, Philadelphia, 1983, page 26.
      
      Note that the month names are taken from the southern dialect
      of Coptic, the latest form of the Egyptian language.
      
   4. The ancient Egyptian calendar consisted of 12 months of 30 days,
      and an epagomenal period of 5 days, to make a total of 365 days.
      The epagomenal period is here treated as a thirteenth 'month'. The
      name 'Epagomena' refers to the identity of this period, and is not
      intended to represent the 'name' of this period in Egyptian.
      
   5. The 'early' month names are returned by the routine in this series,
      'egyptian_month_name_early ()'.  The Greek or Coptic names are
      returned by the routine 'egyptian_month_name_greek ()'. 
*/

#include <stdio.h>

char *egyptian_month_name_late (int month_index)
{
   char *month_table [13] = {"Thout", "Paape", "Hator", "Kiahk",
                             "Tobe", "Mshir", "Parmhat", "Parmute", 
                             "Pashons", "Paone", "Epep", "Mesore", 
                             "Epagomena"};

   if ( (month_index < 1) || (month_index > 13) )
      return (NULL);

   return (month_table [month_index - 1]);
}

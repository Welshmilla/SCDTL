/* egmnthng.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the ancient Egyptian month of the year for an 
   integer in the range of 1 to 13, representing the month number. The 
   month name is given in ASCII characters.
   
   The name returned is the 'Greek' name, familiar to us through Greek 
   and Coptic documents, and associated with Egyptian years in Arabic
   and Latin works on astronomy. The time period of use for these names
   is the latest, after the Persian period, and is the same as that
   covered by the 'late' month name routine.
   
   INPUTS:
   1. month_index, integer representing the month, as:
   
       1 = Thoth      5 = Tybi          9 = Pachon    13 = Epagomena  
       2 = Phaophi    6 = Mekheir      10 = Payni  
       3 = Athyr      7 = Phamenoth    11 = Epiphi        
       4 = Khoiak     8 = Pharmouthi   12 = Mesore        
      
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 13 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 11 characters 
      in length, including the terminating null.
      
   3. The names of the months are taken from the list supplied in Otto
      Neugebauer, "A History of Ancient Mathematical Astronomy",
      Part Two, Springer-Verlag, New York, 1975, page 560.
      
   4. The ancient Egyptian calendar consisted of 12 months of 30 days,
      and an epagomenal period of 5 days, to make a total of 365 days.
      The epagomenal period is here treated as a thirteenth 'month'. The
      name 'Epagomena' refers to the identity of this period, and is not
      intended to represent the 'name' of this period in Egyptian.

   5. The month names used for the 'early' part of Egyptian history,
      when three seasons were divided into four months (prior to the
      Persian period), are given by the routine in this series,
      'egyptian_month_name_early ()'. The month names used in the 'late'
      period, given in Coptic, are returned by the routine in this series,
      'egyptian_month_name_late ()'. This latter routine covers the same
      time period as this routine. The current routine supplies names 
      for the same system, but in the form in which they appeared in 
      Greek documents.
*/

#include <stdio.h>

char *egyptian_month_name_greek (int month_index)
{
   char *month_table [13] = {"Thoth", "Phaophi", "Athyr", "Khoiak",
                             "Tybi", "Mekheir", "Phamenoth", "Pharmouthi", 
                             "Pachon", "Payni", "Epiphi", "Mesore", 
                             "Epagomena"};

   if ( (month_index < 1) || (month_index > 13) )
      return (NULL);

   return (month_table [month_index - 1]);
}

/* mcmnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of the Western Macedonian calendar month of the year 
   for an integer in the range of 1 to 13, representing the month number. 
   The month name is given in ASCII characters.

   The Western Macedonian calendar is luni-solar, with 12 months of 
   alternating 30 and 29 day lengths, and a intercalated month. There is
   no separate epagomenal period at the end of the year. In this routine,
   we include 'Epagomena' as a thirteenth period, to allow this routine
   to be used with the Macedonian calendar, for which month names are not
   known.
   
   INPUTS:
   1. month_index, type int, representing the month, as:
   
       1 = Dios          5 = Dystrus       9 = Panaemus  
       2 = Apellaeus     6 = Xanticus     10 = Lous   
       3 = Andynaeus     7 = Artemisios   11 = Gorpiaeus     
       4 = Peritius      8 = Daesius      12 = Hyperberetaeus
                                          13 = Epagomena
      
   OUTPUTS:
   1. Returned by routine, string, the corresponding name for the month
      number.
      
   NOTES:
   1. Returns NULL for months outside the 1 - 13 range.
   
   2. An output area assigned to hold the result should be large enough
      to contain the returned string, which is a maximum of 15 characters 
      in length, including the terminating null.
      
   3. The names of the months are taken from the list supplied by Frank 
      Parise in "The Book of Calendars", page 9.
*/

#include <stdio.h>

char *macedonian_month_name (int month_index)
{
   char *month_table [13] = {"Dios", "Apellaeus", "Andynaeus", "Peritius",
                             "Dystrus", "Xanticus", "Artemisios", "Daesius", 
                             "Panaemus", "Lous", "Gorpiaeus", 
                             "Hyperberetaeus", "Epagomena"};

   if ( (month_index < 1) || (month_index > 13) )
      return (NULL);

   return (month_table [month_index - 1]);
}

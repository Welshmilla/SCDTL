/* almnthnm.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the name of the month in the Alexandrian calendar.
   
   INPUTS:
   1. month, type int, the index for the month. There are 12 months,
      and an epagomenal period of 5 or 6 days at the end of the year,
      which is considered a 13th 'month'.
      
   OUTPUTS:
   1. Returned by routine, string, the name of the month identified by the
      month index.
      
   NOTES:
   1. The area assigned to receive the output of this routine should be
      large enough to hold the largest string, which is 10 characters,
      including the terminating null.
      
   2. The routine returns NULL for invalid month indices (outside the
      range of 1 to 13).
      
   3. The names are those supplied by Finegan in his 'Handbook of
      Biblical Chronology', page 29. These are 'late' Egyptian names.
      
   4. The term 'Epagomena' simply refers to the epagomenal period, and 
      should not be taken to mean that the original calendar named the
      period in this way.
      
   5. An area set aside to receive the output of this routine must be
      large enough to contain the longest string, which is 15 characters,
      including the terminating null.   
*/

#include <stdio.h>

char *alexandrian_month_name (int month)
{
   char *tab [13] = {"Thoth", "Phaophi", "Hathyr", "Choiak", "Tybi",
                     "Mecheir", "Phamenoth", "Pharmuthi", "Pachon", 
                     "Pauni", "Epeiph", "Mesore", "Epagomena"};
                     
   if ((month < 1) || (month > 13))
      return (NULL);
      
   return (tab [month - 1]);   
}

/* wcmnthab.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns a three-character abbreviation for the name of the 
   month in The World Calendar (WC).
   
   INPUTS:
   1. month, type int, the index for the month. There are 12 months,
      with the standard month names in the Western calendar. 
      
   OUTPUTS:
   1. Returned by routine, string, the name of the month identified by 
      the month index.
      
   NOTES:
   1. The area assigned to receive the output of this routine should be
      large enough to hold the largest string, which is 4 characters,
      including the terminating null.
      
   2. The routine returns NULL for invalid month indices (outside the
      range of 1 to 12).   
*/

#include <stdio.h>

char *wc_month_abbreviation (int month)
{
   char *tab [12] = {"JAN", "FEB", "MAR", "APR", 
                     "MAY", "JUN", "JUL", "AUG", 
                     "SEP", "OCT", "NOV", "DEC"};
                     
   if ((month < 1) || (month > 12))
      return (NULL);
      
   return (tab [month - 1]);   
}

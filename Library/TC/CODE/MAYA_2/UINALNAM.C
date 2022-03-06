/* uinalnam.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name for a particular index, 1 to 19, of a 'uinal', or
   'month' of 20 days, within the Solar Year. Names are those given in 
   'An Introduction to the Study of the Maya Hieroglyphics', Sylvanus 
   Griswold Morley, p45. The last uinal, 'Uayeb', contains only 5 days.
   The Solar Year consists of (18 * 20) + 5 = 365 days.
   
   INPUTS:
   1. index, type int, in range 1 - 19, an index denoting the uinal name.
   
   OUTPUTS:
   1. s, string, containing the uinal name corresponding to the index.
   
   NOTES:
   1. The output area designed to receive the string should be sized to
      contain the maximum length returned by this routine, which is 7
      characters, including the terminating null.
      
   2. Index numbers which are out-of-range are cycled into the range of 
      1 to 19 by modulo 19 assignment.
*/

#include <string.h>
#include "maya_2.h"

void uinal_name (int index, char *s)
{ 
   int i;
   char *name_tab [] = {"Pop", "Uo", "Zip", "Zotz", "Tzec",
                        "Xul", "Yaxkin", "Mol", "Chen", "Yax",
                        "Zac", "Ceh", "Mac", "Kankin", "Muan",
                        "Pax", "Kayab", "Cumhu", "Uayeb"};

   i = normalize_int (index, MOD_19);
   i--;
      
   s [0] = '\0';
   strcpy (s, name_tab [i]);
   
   return;                            
}

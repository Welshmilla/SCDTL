/* scdaynam.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the day name for a particular index, 1 to 20, in the
   Sacred Calendar. Names are those given in 'An Introduction to the
   Study of the Maya Hieroglyphics', by Sylvanus Griswold Morley, p37.
   
   INPUTS:
   1. index, type integer, in range 1 - 20, an index denoting the day name.
   
   OUTPUTS:
   1. s, string, containing the day name corresponding to the index.
   
   NOTES:
   1. The output area designed to receive the string should be sized to
      contain the maximum length returned by this routine, which is 9
      characters, including the terminating null.
      
   2. Index numbers which are out-of-range are cycled into the range of 
      1 to 20 by modulo 20 assignment.
*/

#include <string.h>
#include "maya_2.h"

void sc_day_name (int index, char *s)
{ 
   int i;
   char *name_tab [] = {"Imix", "Ik", "Akbal", "Kan", "Chicchan",
                        "Cimi", "Manik", "Lamat", "Muluc", "Oc",
                        "Chuen", "Eb", "Ben", "Ix", "Men",
                        "Cib", "Caban", "Eznab", "Cauac", "Ahau"};

   i = normalize_int (index, MOD_20);
   i--;
      
   s [0] = '\0';
   strcpy (s, name_tab [i]);
   
   return;                            
}

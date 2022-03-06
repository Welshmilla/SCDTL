/* lodscary.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Utility routine to load the global variable 'sc_array', which holds the 
   day number for each pair of (day, name_index) in a SC_DATE structure. 
   This array is then used by the 'sc_date_to_int' routine whenever the day 
   number must be retrieved for a given SC_DATE.
   
   INPUTS:
   1. None.
   
   OUTPUTS:
   1. sc_array, a type int array of 13 rows by 20 columns, where the
      rows correspond to SC_DATE day numbers, and the columns correspond
      to SC_DATE day name indices.
   
   NOTES:
   1. The array is loaded in standard C fashion, starting with index 0,
      so the indices should be decremented in the access. I.e., the day 
      number for SC_DATE (day 1, name index 1) is found in sc_array [0] [0],
      and so on.
*/

#include "maya_2.h"

void load_sc_array (int sc_array [] [20])
{
   int i;
   struct SC_DATE sc;
   
   for (i = 1; i < 261; i++)
       {
       sc = int_to_sc_date (i);
       sc_array [sc.day - 1] [sc.index - 1] = i;
       }
 
   return;       
}

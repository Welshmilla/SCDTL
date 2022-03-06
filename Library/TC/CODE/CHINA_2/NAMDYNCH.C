/* namdynch.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of a Chinese dynasty, given the standard dynasty
   index.

   INPUTS:
   1. dyn_index, type int, the standard dynasty index for the Chinese
      calendar. Valid values are 1 through 35.   
   OUTPUTS:
   1. Returned by routine, string, the name of the indicated dynasty.
   NOTES:
   1. An output area assigned to receive the output of this routine
      must be large enough to contain the longest string which can
      be returned, which is 16 characters, including the terminating 
      null (dynasty index 5).
   2. This routine returns names in ASCII, using a modified Wade-Giles
      romanization. No characters with orthographic marks are used.
   3. Early 'dynasty' names are 'clan' names.
   4. The Republic of China is treated as the 35th dynasty.
   5. This routine returns NULL for invalid input index values.
*/

#include <stdio.h>

char *name_of_dynasty (int dyn_index)
{
   char *tab1 [35] = {"Yu-hsiung Shih", "Chi-t'ien Shih", "Kao-yang Shih",
                      "Kao-hsin Shih", "T'ao-t'ang Shih", "Yu-yu Shih",
                      "Hsia", "Shang", "Yin", "Chou", "Ts'in", "Western Han",
                      "Hsin", "Eastern Han", "Shu Han", "Wei", "Western Tsin",
                      "Eastern Tsin", "Sung", "Ts'i", "Liang", "Ch'en",
                      "Sui", "T'ang", "P. Liang", "P. T'ang", "P. Tsin",
                      "P. Han", "P. Chou", "Northern Sung", "Southern Sung",
                      "Yuan", "Ming", "Ts'ing", "Republic"};
   
   if ((dyn_index < 1) || (dyn_index > 35))
      return (NULL);

   return (tab1 [dyn_index - 1]);      
}

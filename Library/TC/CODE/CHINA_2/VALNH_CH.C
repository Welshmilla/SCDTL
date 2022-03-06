/* valnh_ch.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine validates the standard 'nien hao' (regnal period) index
   for the Chinese calendar.

   INPUTS:
   1. d, type int, the standard index for dynasty for the Chinese
      calendar. Valid values are 1 through 35.
   2. e, type int, the standard index for emperor for the Chinese
      calendar. Valid values depend upon the dynasty index.
   3. n, type int, the standard index for 'nien hao' for the Chinese
      calendar. Valid values depend upon the indices for dynasty and
      emperor.   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the given 
      'nien hao' index is valid. Return values are:
      
      0 = given 'nien hao' index IS NOT valid
      1 = given 'nien hao' index IS     valid.
   NOTES:
   1. The routine assumes the use of the SCDTL standard indices
      for the Chinese calendar. 
      
   2. The last dynasty index is 35, which indicates the Republic of 
      China, founded in A.D. 1912. Common Chinese scholarly practice
      is to use the 1912 date as an era for Chinese dates. The change
      of government in 1949 is not recognized in the calendar, in
      current Chinese usage. 
      
   3. The routine also validates the dynasty and emperor indices as 
      upper-level units.
*/

#include "china_2.h"

int valid_nien_hao (int d, int e, int n)
{
   if (!valid_emperor (d, e))
      return (0);
      
   if (n < 1)
      return (0);
      
   if (n > nien_hao_for_emperor (d, e))
      return (0);
      
   return (1);         
}

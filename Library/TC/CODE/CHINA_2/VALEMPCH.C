/* valempch.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine validates the standard emperor index for the Chinese calendar.

   INPUTS:
   1. d, type int, the standard index for dynasty for the Chinese
      calendar. Valid values are 1 through 35.
   2. e, type int, the standard index for emperor for the Chinese
      calendar. Valid values depend upon the dynasty index.   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the given 
      emperor index is valid. Return values are:
      
      0 = given emperor index IS NOT valid
      1 = given emperor index IS     valid.
   NOTES:
   1. The routine assumes the use of the SCDTL standard indices
      for the Chinese calendar. 
      
   2. The last dynasty index is 35, which indicates the Republic of 
      China, founded in A.D. 1912. Common Chinese scholarly practice
      is to use the 1912 date as an era for Chinese dates. The change
      of government in 1949 is not recognized in the calendar as a 
      change of dynasty, in current Chinese usage. 
      
   3. The routine also validates the dynasty index as an upper-level
      unit.
*/

#include "china_2.h"

int valid_emperor (int d, int e)
{
   if (!valid_dynasty (d))
      return (0);
      
   if (e < 1)
      return (0);
      
   if (e > emperors_for_dynasty (d))
      return (0);
      
   return (1);         
}

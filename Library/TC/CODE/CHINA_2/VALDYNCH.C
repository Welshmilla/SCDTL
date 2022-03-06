/* valdynch.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine validates the standard dynasty index for the Chinese calendar.

   INPUTS:
   1. d, type int, the standard index for dynasty for the Chinese
      calendar. Valid values are 1 through 35.
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the given 
      dynasty index is valid. Return values are:
      
      0 = given dynasty index IS NOT valid
      1 = given dynasty index IS     valid.
   NOTES:
   1. The routine assumes the use of the SCDTL standard indices
      for the Chinese calendar. 
      
   2. The last dynasty index is 35, which indicates the Republic of 
      China, founded in A.D. 1912. Common Chinese scholarly practice
      is to use the 1912 date as an era for Chinese dates. The change
      of government in 1949 is not recognized in the calendar as a 
      change of dynasty, in current Chinese usage.
*/

int valid_dynasty (int d)
{
   if ((d < 1) || (d > 35))
      return (0);
      
   return (1);   
}

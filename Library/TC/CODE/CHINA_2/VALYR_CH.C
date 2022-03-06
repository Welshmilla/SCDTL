/* valyr_ch.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine validates the standard year index for the Chinese calendar.

   INPUTS:
   1. d, type int, the standard index for dynasty for the Chinese
      calendar. Valid values are 1 through 35.
   2. e, type int, the standard index for emperor for the Chinese
      calendar. Valid values depend upon the dynasty index.
   3. n, type int, the standard index for 'nien hao' for the Chinese
      calendar. Valid values depend upon the indices for dynasty and
      emperor.   
   4. y, type int, the standard index for year for the Chinese
      calendar. Valid values depend upon the indices for dynasty,
      emperor and 'nien hao'.   
   OUTPUTS:
   1. Returned by routine, type int, an indicator whether the given 
      year index is valid. Return values are:
      
      0 = given year index IS NOT valid
      1 = given year index IS     valid.
   NOTES:
   1. The routine assumes the use of the SCDTL standard indices
      for the Chinese calendar. 

   2. The last dynasty index is 35, which indicates the Republic of 
      China, founded in A.D. 1912. Common Chinese scholarly practice
      is to use the 1912 date as an era for Chinese dates. The change
      of government in 1949 is not recognized in the calendar, in
      current Chinese usage.
      
   3. The 'nien hao' is the 'regnal period', and may be treated as
      a time unit, intermediate between 'emperor' and 'year'.
      
   4. The routine also validates the dynasty, emperor and 'nien hao'
      indices as upper-level units.   
*/

#include "china_2.h"

int valid_year_chinese (int d, int e, int n, int y)
{
   if (!valid_nien_hao (d, e, n))
      return (0);
      
   if (y < 1)
      return (0);
      
   if (y > years_for_nien_hao (d, e, n))
      return (0);
      
   return (1);      
}

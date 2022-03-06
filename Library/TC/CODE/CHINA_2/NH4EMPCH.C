/* nh4empch.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine returns the number of 'nien hao', or regnal periods, for
   a given Chinese emperor, identified by standard dynasty and emperor
   indices.

   INPUTS:
   1. d, type int, the standard SCDTL dynasty index. Valid values 
      are 1 - 35.
   2. e, type int, the standard SCDTL emperor index. Valid values 
      vary with the dynasty index, and are returned by the routine 
      in this series, 'emperors_for_dynasty ()'.
       
   OUTPUTS:
   1. Returned by routine, type int, the number of 'nien hao' for the
      given emperor within the given dynasty.
   
   NOTES:
   1. The 'nien hao' were not used before the Western Han dynasty (dynasty
      index 12), and were not used by the first 3 emperors of that dynasty.
      The 'nien hao' tradition was abolished by the Republic. The number 
      of 'nien hao' is assigned a value of '1' for those periods when the
      tradition was not observed.
      
   2. This routine returns a value of '0' for invalid dynasty or emperor
      index values. No other validation is performed, and no warning is
      issued in this case.

   3. The 'nien hao' were used to distinguish groups of years as having a
      certain character as a period. In some cases, the 'nien hao' is 
      applied to only one year, in other cases to many years. In some 
      cases, an emperor distinguished many 'nien hao' during his reign,
      while in other cases, the entire reign was associated with a single
      'nien hao'. During the final dynasties, the tradition was to 
      associate a single 'nien hao' with the entire period of the reign.
      
   4. All 'nien hao' were named. Use the routine in this series, 
      'name_of_nien_hao ()', to return these names.
*/

#include "china_2.h"

int nien_hao_for_emperor (int d, int e)
{
   int tab12 [14] = {1, 1, 1, 2, 3, 11, 3, 7, 4, 7, 2, 1, 2, 1};
   int tab14 [12] = {2, 1, 3, 2, 1, 5, 5, 1, 1, 7, 4, 3};
   int tab15 [2] = {1, 4};
   int tab17 [4] = {3, 7, 1, 1};
   int tab18 [11] = {3, 1, 2, 1, 2, 2, 1, 1, 2, 3, 1};
   int tab19 [7] = {1, 1, 1, 2, 2, 1, 1};
   int tab20 [5] = {1, 1, 2, 1, 1};
   int tab21 [4] = {7, 1, 1, 2};
   int tab22 [5] = {1, 2, 1, 1, 2};
   int tab23 [3] = {2, 1, 1};
   int tab24 [23] = {1, 1, 14, 1, 1, 10, 2, 1, 3, 4, 3, 3, 
                     1, 1, 1, 1, 2, 1, 1, 1, 5, 6, 1};
   int tab25 [2] = {2, 3};
   int tab26 [4] = {1, 2, 1, 1};
   int tab27 [2] = {1, 2};
   int tab28 [2] = {2, 1};
   int tab30 [9] = {3, 5, 5, 9, 1, 2, 3, 6, 1};
   int tab31 [9] = {2, 3, 1, 4, 8, 1, 1, 1, 1};
   int tab32 [9] = {1, 2, 1, 2, 1, 1, 1, 1, 3};

   if ((d < 1) || (d > 35))
      return (0);

   if ((e < 1) || (e > emperors_for_dynasty (d)))
      return (0);
      
   if ((d > 0) && (d < 12))
      return (1);
      
   if (d == 12)
      return (tab12 [e - 1]);
      
   if (d == 13)
      return (3);
 
   if (d == 14)
      return (tab14 [e - 1]);
 
   if (d == 15)
      return (tab15 [e - 1]);
               
   if (d == 16)
      return (1);
      
   if (d == 17)
      return (tab17 [e - 1]);   
 
   if (d == 18)
      return (tab18 [e - 1]);
 
   if (d == 19)
      return (tab19 [e - 1]);
 
   if (d == 20)
      return (tab20 [e - 1]);
 
   if (d == 21)
      return (tab21 [e - 1]);
 
   if (d == 22)
      return (tab22 [e - 1]);
 
   if (d == 23)
      return (tab23 [e - 1]);
 
   if (d == 24)
      return (tab24 [e - 1]);
 
   if (d == 25)
      return (tab25 [e - 1]);
    
   if (d == 26)
      return (tab26 [e - 1]);
 
   if (d == 27)
      return (tab27 [e - 1]);
      
    if (d == 28)
      return (tab28 [e - 1]);
 
   if (d == 29)
      return (1);
    
   if (d == 30)
      return (tab30 [e - 1]);
 
   if (d == 31)
      return (tab31 [e - 1]);  
 
   if (d == 32)
      return (tab32 [e - 1]);
 
   if ((d == 33) || (d == 34) || (d == 35))
      return (1);

   return (0);   
}

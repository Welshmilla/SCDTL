/* yrs4nhch.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine in the Chinese calendar series to return the number of 
   years in a 'nien hao', or regnal period.
   
   INPUTS:
   1. d, type int, the standard SCDTL dynasty index. Valid values
      are 1 - 35.
   2. e, type int, the standard SCDTL emperor index. Valid values
      depend upon the dynasty, and are returned by the routine in
      this series, 'emperors_for_dynasty ()'.
   3. n, type int, the standard SCDTL 'nien hao' index. Valid values
      depend upon the dynasty and emperor, and are returned by the
      routine in this series, 'nien_hao_for_emperor ()'.
   
   OUTPUTS:
   1. Returned by routine, type int, the number of years in the 
      given 'nien hao' for the given emperor for the given dynasty.
      
   NOTES:
   1. The number of years in a given 'nien hao' is simply a matter
      of historical record. This routine simply performs a table 
      look-up for the appropriate indices to return values. There 
      are no tricks in this routine. The method is not 'efficient'
      from the standpoint of execution. The technique was chosen
      to simplify maintenance, since user changes and additions 
      are more likely for this calendar.
      
   2. This routine returns a value of '0' for invalid values for
      the inputs. No other validation is performed, and no warning
      is issued in this case.
      
   3. This routine returns a value of '88' for dynasty index 35, 
      which is the Republic of China. This value carries the Chinese 
      calendar forward through the year A.D. 2000, which is the last 
      year included in the most commonly used tables. 
*/

#include "china_2.h"

int years_for_nien_hao (int d, int e, int n)
{
   int tab4 [2] = {70, 9};
   int tab7 [18] = {7, 10, 29, 13, 28, 40, 22, 17, 26, 
                    18, 16, 59, 21, 20, 31, 11, 13, 51};
   int tab8 [17] = {13, 12, 29, 25, 17, 12, 75, 11, 
                    15, 9, 20, 16, 25, 32, 25, 17, 14};
   int tab9 [12] = {14, 21, 10, 59, 7, 33, 6, 8, 4, 13, 35, 63};
   int tab10 [35] = {7, 37, 26, 18, 41, 16, 12, 30, 46, 37, 14, 
                     46, 11, 51, 23, 15, 5, 25, 33, 6, 6, 21, 
                     14, 27, 25, 44, 7, 28, 15, 24, 26, 7, 48, 6, 59};
   int tab11 [5] = {5, 1, 3, 37, 3};
   int tab12 [3] = {12, 7, 8};
   int tab12_4 [2] = {16, 7};
   int tab12_5 [3] = {7, 6, 3};
   int tab12_6 [11] = {6, 6, 6, 6, 6, 6, 4, 4, 4, 4, 2};
   int tab12_7 [3] = {6, 6, 1};
   int tab12_8 [7] = {4, 4, 4, 4, 4, 4, 1};
   int tab12_9 [4] = {5, 5, 5, 1};
   int tab12_10 [7] = {4, 4, 4, 4, 4, 4, 2};
   int tab12_11 [2] = {4, 2};
   int tab12_13 [2] = {2, 1};
   int tab13 [3] = {5, 6, 3};
   int tab14 [12] [7] = {{31, 2,  0, 0, 0, 0, 0}, {18, 0,  0, 0, 0, 0, 0},
                         { 8, 3,  2, 0, 0, 0, 0}, {16, 1,  0, 0, 0, 0, 0},
                         { 1, 0,  0, 0, 0, 0, 0}, { 7, 6,  1, 1, 4, 0, 0},
                         { 6, 4,  6, 2, 1, 0, 0}, { 1, 0,  0, 0, 0, 0, 0},
                         { 1, 0,  0, 0, 0, 0, 0}, { 3, 1,  2, 2, 3, 9, 1},
                         { 4, 6,  6, 6, 0, 0, 0}, { 4, 2, 25, 0, 0, 0, 0}};   
   int tab15 [4] = {15, 20, 5, 1};
   int tab17 [4] [7] = {{10, 5, 10, 0, 0, 0, 0},
                        { 1, 9,  1, 1, 2, 2, 1},
                        { 6, 0,  0, 0, 0, 0, 0},
                        { 4, 0,  0, 0, 0, 0, 0}};
   int tab18 [11] [3] = {{ 1,  4,  1}, { 3,  0,  0}, { 9,  8,  0},
                         { 2,  0,  0}, {12,  5,  0}, { 1,  3,  0},
                         { 5,  0,  0}, { 2,  0,  0}, { 3, 21,  0},
                         { 5,  3, 14}, { 1,  0,  0}};
   int tab19 [7] [2] = {{3, 0}, {1, 0}, {30, 0}, {3, 8}, {7, 1},
                        {4, 0}, {2, 0}};
   int tab20 [5] [2] = {{4, 0}, {11, 0}, {4, 1}, {2, 0}, {1, 0}};
   int tab21_1 [7] = {18, 7, 2, 6, 11, 1, 3};                        
   int tab21_24 [4] = {0, 2, 3, 1};
   int tab22 [5] [2] = {{3, 0}, {6, 1}, {2, 0}, {14, 0}, {4, 3}};
   int tab23 [3] [2] = {{11, 4}, {12, 0}, {1, 0}};
   int tab24_3 [14] = {6, 5, 3, 2, 2, 2, 4, 2, 3, 1, 1, 1, 1, 1};
   int tab24_6 [10] = {1, 2, 2, 1, 1, 1, 1, 2, 1, 4};
   int tab24_7 [2] = {2, 3};
   int tab24_9 [3] = {1, 29, 14};
   int tab24_10 [4] = {2, 2, 2, 1};
   int tab24_11 [3] = {2, 1, 14};
   int tab24_12 [3] = {4, 1, 20};
   int tab24_17 [2] = {9, 5};
   int tab24_21 [5] = {6, 1, 4, 3, 1};
   int tab24_22 [6] = {1, 2, 2, 4, 3, 3};
   int tab24_single [23] = {9, 23, 0, 1, 4, 0, 0, 2, 0, 0, 0, 0, 
                            1, 15, 4, 2, 0, 6, 13, 14, 0, 0, 3};
   int tab25 [2] [3] = {{4, 2, 0}, {2, 6, 2}};
   int tab26 [4] [2] = {{3, 0}, {4, 4}, {1, 0}, {1, 0}};
   int tab27 [2] [2] = {{7, 0}, {1, 3}};
   int tab28 [2] [2] = {{1, 1}, {2, 0}};
   int tab29 [2] = {3, 6};
   int tab30 [9] [9] = {{3, 5, 8, 0, 0, 0, 0, 0, 0},
                        {8, 4, 2, 5, 3, 0, 0, 0, 0},
                        {6, 4, 9, 5, 1, 0, 0, 0, 0},
                        {9, 2, 4, 2, 1, 8, 5, 2, 8},
                        {4, 0, 0, 0, 0, 0, 0, 0, 0},
                        {10, 8, 0, 0, 0, 0, 0, 0, 0},
                        {8, 4, 3, 0, 0, 0, 0, 0, 0},
                        {1, 5, 4, 7, 1, 7, 0, 0, 0},
                        {1, 0, 0, 0, 0, 0, 0, 0, 0}};
   int tab31 [9] [8] = {{4, 32, 0, 0, 0, 0, 0, 0},
                        {2, 9, 16, 0, 0, 0, 0, 0},
                        {5, 0, 0, 0, 0, 0, 0, 0},
                        {6, 4, 3, 17, 0, 0, 0, 0},
                        {3, 6, 3, 4, 12, 6, 1, 5},
                        {10, 0, 0, 0, 0, 0, 0, 0},
                        {1, 0, 0, 0, 0, 0, 0, 0},
                        {2, 0, 0, 0, 0, 0, 0, 0},
                        {2, 0, 0, 0, 0, 0, 0, 0}};
   int tab32 [9] [3] = {{15, 0, 0}, {2, 11, 0}, {4, 0, 0},
                        {2, 7, 0}, {3, 0, 0}, {4, 0, 0},
                        {2, 0, 0}, {3, 0, 0}, {2, 6, 27}};
   int tab33 [19] ={31, 4, 22, 1, 10, 14, 7, 8, 23, 
                    18, 16, 45, 6, 47, 1, 7, 17, 2, 15};
   int tab34 [9] = {61, 13, 60, 25, 30, 11, 13, 34, 3};                    
                        
   if ((d < 1) || (d > 35))
      return (0);
      
   if ((e < 1) || (e > emperors_for_dynasty (d)))
      return (0);
      
   if ((n < 0) || (n > nien_hao_for_emperor (d, e)))
      return (0);
      
   if (d == 1)
      return (100);
      
   if (d == 2)
      return (84);
      
   if (d == 3)
      return (78);
      
   if (d == 4)
      return (tab4 [e - 1]);
      
   if (d == 5)
      return (100);
      
   if (d == 6)
      return (50);
      
   if (d == 7)
      return (tab7 [e - 1]);
      
   if (d == 8)
      return (tab8 [e - 1]);   
      
   if (d == 9)
      return (tab9 [e - 1]);                     
               
   if (d == 10)
      return (tab10 [e - 1]);

   if (d == 11)
      return (tab11 [e - 1]);
 
   if ((d == 12) && (e < 4))
      return (tab12 [e - 1]);

   if ((d == 12) && (e == 4))
      return (tab12_4 [n - 1]);
      
   if ((d == 12) && (e == 5))
      return (tab12_5 [n - 1]);   
 
   if ((d == 12) && (e == 6))
      return (tab12_6 [n - 1]);
      
   if ((d == 12) && (e == 7))
      return (tab12_7 [n - 1]);   
      
   if ((d == 12) && (e == 8))
      return (tab12_8 [n - 1]);   
      
   if ((d == 12) && (e == 9))
      return (tab12_9 [n - 1]);
      
   if ((d == 12) && (e == 10))
      return (tab12_10 [n - 1]);   
      
   if ((d == 12) && (e == 11))
      return (tab12_11 [n - 1]);   
 
   if ((d == 12) && (e == 12))
      return (5);
 
   if ((d == 12) && (e == 13))
      return (tab12_13 [n - 1]);
 
   if ((d == 12) && (e == 14))
      return (2);
      
   if (d == 13)
      return (tab13 [n - 1]);
      
   if (d == 14)
      return (tab14 [e - 1] [n - 1]);
      
   if ((d == 15) && (e == 1))            
      return (2);
      
   if ((d == 15) && (e == 2))
      return (tab15 [n - 1]);
      
   if (d == 16)
      return (1);
      
   if (d == 17)
      return (tab17 [e - 1] [n - 1]);
      
   if (d == 18)
      return (tab18 [e - 1] [n - 1]);   
      
   if (d == 19)
      return (tab19 [e - 1] [n - 1]);   
               
   if (d == 20)
      return (tab20 [e - 1] [n - 1]);
 
   if ((d == 21) && (e == 1))
      return (tab21_1 [n - 1]);
 
   if ((d == 21) && (e > 1))
      return (tab21_24 [e - 1]);
      
   if (d == 22)
      return (tab22 [e - 1] [n - 1]);
      
   if (d == 23)
      return (tab23 [e - 1] [n - 1]);
      
   if ((d == 24) && (e == 3))
      return (tab24_3 [n - 1]);
   
   if ((d == 24) && (e == 6))
      return (tab24_6 [n - 1]);
   
   if ((d == 24) && (e == 7))
      return (tab24_7 [n - 1]);
   
   if ((d == 24) && (e == 9))
      return (tab24_9 [n - 1]);
   
   if ((d == 24) && (e == 10))
      return (tab24_10 [n - 1]);            
      
   if ((d == 24) && (e == 11))
      return (tab24_11 [n - 1]);   
      
   if ((d == 24) && (e == 12))
      return (tab24_12 [n - 1]);
      
   if ((d == 24) && (e == 17))
      return (tab24_17 [n - 1]);   
      
   if ((d == 24) && (e == 21))
      return (tab24_21 [n - 1]);   
      
   if ((d == 24) && (e == 22))
      return (tab24_22 [n - 1]);   
      
   if (d == 24)
      return (tab24_single [e - 1]);
 
   if (d == 25)
      return (tab25 [e - 1] [n - 1]);
      
   if (d == 26)
      return (tab26 [e - 1] [n - 1]);   
      
   if (d == 27)
      return (tab27 [e - 1] [n - 1]);   
      
   if (d == 28)
      return (tab28 [e - 1] [n - 1]);   
      
   if (d == 29)
      return (tab29 [e - 1]);
      
   if (d == 30)
      return (tab30 [e - 1] [n - 1]);   
      
   if (d == 31)
      return (tab31 [e - 1] [n - 1]);  
 
   if (d == 32)
      return (tab32 [e - 1] [n - 1]);
 
   if (d == 33)
      return (tab33 [e - 1]);
 
   if (d == 34)
      return (tab34 [e - 1]);
      
   if (d == 35)
      return (88);
      
   return (0);   
}

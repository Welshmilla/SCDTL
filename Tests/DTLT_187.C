/* dtlt_187.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of the Chinese calendar functions associated with the 
   standard indices for dynasty, emperor, 'nien hao' and year.
   
*/

#include <stdio.h>
#include "china_2.h"

int yr_cnt;
void print_util_1 (int i, int j);
void print_util_2 (int i, int j);

void main (void)
{
   int i, j, k;
   
   printf ("Test of Chinese calendar functions using standard indices.\n");
   printf ("Test 1. Test of dynasty names.\n");
   printf ("Dynasty   Name\n");
   printf ("-------   --------------------\n\n");
   
   for (i = 0; i < 37; i++)
       printf ("%7d   %20s\n", i, name_of_dynasty (i));
       
   printf ("\nTest 2. Test of number of emperors for each dynasty.\n");
   printf ("Dynasty   Number\n");
   printf ("-------   ------\n\n");
       
   for (i = 0; i < 37; i++)
       printf ("%7d   %6d\n", i, emperors_for_dynasty (i));
       
   printf ("\nTest 3. Test of emperor names in each dynasty.\n");
   printf ("Dyn   Name                   Emp   Name\n");
   printf ("---   --------------------   ---   --------------------\n\n");
       
   for (i = 1; i < 36; i++)
       {
       for (j = 1; j <= emperors_for_dynasty (i); j++)
           printf ("%3d   %20s   %3d   %20s\n", 
                   i, name_of_dynasty (i), j, name_of_emperor (i, j));    
       }
       
   printf ("\nTest 4. Test of nien hao for emperor.\n");
   printf ("Dyn   Emp   Nien hao\n");
   printf ("---   ---   --------\n\n");
       
   for (i = 1; i < 36; i++)
       {
       for (j = 1; j <= emperors_for_dynasty (i); j++)
           printf ("%3d   %3d   %8d\n", 
                   i, j, nien_hao_for_emperor (i, j));    
       }
       
   printf ("\nTest 5. Test of years for nien hao.\n");
   printf ("Dyn   Emp   Nien hao   Years\n");
   printf ("---   ---   --------   -----\n\n");

   for (i = 1; i < 36; i++)
       {
       for (j = 1; j <= emperors_for_dynasty (i); j++)
           {
           for (k = 1; k <= nien_hao_for_emperor (i, j); k++)
               {
               printf ("%3d   %3d   %8d   %5d\n", 
                       i, j, k, years_for_nien_hao (i, j, k));
               }
           }
       }
       
   printf ("\nTest 6. Test of chronological table.\n");
   printf ("                                                Reign\n");
   printf (" Dynasty Name      Emperor Name     NH   Yrs   starts\n");
   printf ("--------------- ------------------- --   ---   ------\n\n");

   yr_cnt = -2673;
   
   for (i = 1; i < 12; i++)
       {
       for (j = 1; j <= emperors_for_dynasty (i); j++)
           print_util_1 (i, j);
       }
       
   for (j = 1; j < 14; j++)
       print_util_1 (12, j);
           
   for (j = 1; j <= emperors_for_dynasty (i); j++)
       print_util_1 (13, j);

   print_util_1 (12, 14);       

   for (i = 14; i < 36; i++)
       {
       for (j = 1; j <= emperors_for_dynasty (i); j++)
           print_util_1 (i, j);
       }
       
   printf ("\nTest 7. Test of chronological table with nien hao names.\n");
   printf (
   "                                                           Reign\n");
   printf (
   " Dynasty Name      Emperor Name            Nien hao        starts\n");
   printf (
   "--------------- ------------------- ---------------------- ------\n\n");

   yr_cnt = -2673;
   
   for (i = 1; i < 12; i++)
       {
       for (j = 1; j <= emperors_for_dynasty (i); j++)
           print_util_2 (i, j);
       }
       
   for (j = 1; j < 14; j++)
       print_util_2 (12, j);
           
   for (j = 1; j <= emperors_for_dynasty (i); j++)
       print_util_2 (13, j);

   print_util_2 (12, 14);       

   for (i = 14; i < 36; i++)
       {
       for (j = 1; j <= emperors_for_dynasty (i); j++)
           print_util_2 (i, j);
       }    

   printf ("\nEnd of Chinese calendar tests for standard indices.\n");

   return;
}

void print_util_1 (int i, int j)
{
   int k, n, ybc;
   
   for (k = 1; k <= nien_hao_for_emperor (i, j); k++)
       {
       n = years_for_nien_hao (i, j, k);
       
       if (yr_cnt < 1)
          {
          ybc = 1 - yr_cnt;
          printf ("%15s %19s %2d   %3d   %6d BC\n", 
                  name_of_dynasty (i), 
                  name_of_emperor (i, j), k, n, ybc);
          }
       else
          {
          printf ("%15s %19s %2d   %3d   %6d\n", 
                  name_of_dynasty (i), 
                  name_of_emperor (i, j), k, n, yr_cnt);
          }
             
       yr_cnt += n;
       }
       
    return;   
}

void print_util_2 (int i, int j)
{
   int k, n, ybc;
   
   for (k = 1; k <= nien_hao_for_emperor (i, j); k++)
       {
       n = years_for_nien_hao (i, j, k);
       
       if (yr_cnt < 1)
          {
          ybc = 1 - yr_cnt;
          printf ("%15s %19s %22s %6d BC\n", 
                  name_of_dynasty (i), 
                  name_of_emperor (i, j), 
                  name_of_nien_hao (i, j, k), ybc);
          }
       else
          {
          printf ("%15s %19s %22s %6d\n", 
                  name_of_dynasty (i), 
                  name_of_emperor (i, j), 
                  name_of_nien_hao (i, j, k), yr_cnt);
          }
             
       yr_cnt += n;
       }
       
    return;   
}

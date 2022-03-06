/* dtlt_189.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Program tests various validation and related unit-counting functions 
   for the Chinese calendar.

   This program uses one example date file, covering the'Shu Han' dynasty,
   dynasty index 15.
*/

#include <stdio.h>
#include <string.h>
#include "china_2.h"

void print_util_1 (int d, int e);
void print_util_2 (int d, int e, int n);
void print_util_3 (int d, int e, int n, int y);
void print_util_4 (int d, int e, int n, int y);
void print_util_5 (int d, int e, int n, int y, int m);
void print_util_6 (int d, int e, int n, int y);
void print_util_7 (int d, int e, int n, int y, int m, int da);
void print_util_8 (int d, int e, int n, int y, int m, int da);

void main (void)
{
   char buff [11];
   int d, e, n, y, m, da;
   
   printf ("Test validation/unit-count functions for Chinese calendar.\n");
   printf ("\nTest 1. Test 'valid_dynasty ()' function.\n");
   printf ("Dynasty #   Valid\n");
   printf ("---------   -----\n\n");
   
   for (d = -1; d < 38; d++)
      {
      if (valid_dynasty (d))
         strcpy (buff, "Yes");
      else
         strcpy (buff, "No");   
         
      printf ("%9d   %5s\n", d, buff);
      }
      
   printf ("\nTest 2. Test 'valid_emperor ()' function.\n");
   printf ("Dyn #   Emperor #   Valid\n");
   printf ("-----   ---------   -----\n\n");
   
   print_util_1 (-1, 1);
       
   for (e = -1; e < (emperors_for_dynasty (d) + 2); e++)
       print_util_1 (1, e);    
       
   for (e = -1; e < (emperors_for_dynasty (d) + 2); e++)
       print_util_1 (14, e);

   for (e = -1; e < (emperors_for_dynasty (d) + 2); e++)
       print_util_1 (35, e);

   print_util_1 (36, 1);
      
   printf ("\nTest 3. Test 'valid_nien_hao ()' function.\n");
   printf ("Dyn #   Emp #   Nien Hao #   Valid\n");
   printf ("-----   -----   ----------   -----\n\n");
   
   print_util_2 (-1, 1, 1);
   print_util_2 (1, -1, 1);

   printf ("\n");
      
   for (n = -1; n < (nien_hao_for_emperor (24, 22) + 2); n++)
       print_util_2 (24, 22, n);
      
   printf ("\n");
   
   print_util_2 (24, 23, 1);
   print_util_2 (24, 24, 1);
   print_util_2 (35, 1, 1);
   print_util_2 (35, 1, 2);
      
   printf ("\nTest 4. Test 'valid_year_chinese ()' function.\n");
   printf ("Dyn #   Emp #   N h #   Year #   Valid\n");
   printf ("-----   -----   -----   ------   -----\n\n");

   print_util_3 (-1, 1, 1, 1);
   print_util_3 (1, -1, 1, 1);
   print_util_3 (1, 1, -1, 1);

   printf ("\n");
   
   for (y = -1; y < (years_for_nien_hao (27, 1, 1) + 2); y++)
       print_util_3 (27, 1, 1, y);

   printf ("\n");
   
   for (y = -1; y < (years_for_nien_hao (31, 2, 2) + 2); y++)
       print_util_3 (31, 2, 2, y);    

   printf ("\n");
   
   print_util_3 (35, 1, 1, 0);
   print_util_3 (35, 1, 1, 1);
   print_util_3 (35, 1, 1, 20);
   print_util_3 (35, 1, 1, 88);
   print_util_3 (35, 1, 1, 89);

   printf ("\nTest 5. Test 'chinese_months_in_year ()' function.\n");
   printf ("                        # of\n");
   printf ("Dyn   Emp   Nh   Yr#   Months\n");
   printf ("---   ---   --   ---   ------\n\n");

   print_util_4 (-1, 1, 1, 1);
   print_util_4 (1, -1, 1, 1);
   print_util_4 (1, 1, -1, 1);
   print_util_4 (1, 1, 1, -1);
   print_util_4 (14, 1, 1, 1);

   printf ("\n");
   
   d = 15;
   
   for (e = 1; e <= emperors_for_dynasty (d); e++)
       {
       for (n = 1; n <= nien_hao_for_emperor (d, e); n++)
           {
           for (y = 1; y <= years_for_nien_hao (d, e, n); y++)
               print_util_4 (d, e, n, y);               
           }
       }
   
   printf ("\n");
   
   print_util_4 (15, 2, 4, 2);
   print_util_4 (15, 2, 5, 1);
   print_util_4 (15, 3, 1, 1);
   print_util_4 (16, 1, 1, 1);
   
   printf ("\nTest 6. Test 'chinese_days_in_month ()' function.\n");
   printf ("                             # of\n");
   printf ("Dyn   Emp   Nh   Yr#   Mo#   Days\n");
   printf ("---   ---   --   ---   ---   ----\n\n");

   print_util_5 (-1, 1, 1, 1, 1);
   print_util_5 (1, -1, 1, 1, 1);
   print_util_5 (1, 1, -1, 1, 1);
   print_util_5 (1, 1, 1, -1, 1);
   print_util_5 (1, 1, 1, 1, -1);
   print_util_5 (14, 1, 1, 1, 1);
   
   printf ("\n");

   for (y = 1; y < (years_for_nien_hao (15, 1, 1) + 1); y++)
       {   
       for (m = 1; m < 15; m++)
           print_util_5 (15, 1, 1, y, m);
           
       printf ("\n");    
       }

   print_util_5 (15, 2, 3, 4, 13);   
   print_util_5 (15, 2, 4, 2, 1);
   print_util_5 (15, 2, 5, 1, 1);
   print_util_5 (15, 3, 1, 1, 1);
   print_util_5 (16, 1, 1, 1, 1);
       
   printf ("\nTest 7. Test 'chinese_days_in_year ()' function.\n");
   printf ("                       # of\n");
   printf ("Dyn   Emp   Nh   Yr#   Days\n");
   printf ("---   ---   --   ---   ----\n\n");

   print_util_6 (-1, 1, 1, 1);
   print_util_6 (1, -1, 1, 1);
   print_util_6 (1, 1, -1, 1);
   print_util_6 (1, 1, 1, -1);
   print_util_6 (14, 1, 1, 1);

   printf ("\n");
      
   d = 15;
   
   for (e = 1; e <= emperors_for_dynasty (d); e++)
       {
       for (n = 1; n <= nien_hao_for_emperor (d, e); n++)
           {
           for (y = 1; y <= years_for_nien_hao (d, e, n); y++)
               print_util_6 (d, e, n, y);
           }   
       }    

   printf ("\n");
   
   print_util_6 (15, 2, 4, 2);
   print_util_6 (15, 2, 5, 1);
   print_util_6 (15, 3, 1, 1);
   print_util_6 (16, 1, 1, 1);

   printf ("\nTest 8. Test 'valid_date_chinese ()' function.\n");
   printf ("Dy#   Em#   Nh#   Yr#   Mo#   Da#   Validity\n");
   printf ("---   ---   ---   ---   ---   ---   --------\n\n");

   print_util_7 (-1, 1, 1, 1, 1, 1);
   print_util_7 (1, -1, 1, 1, 1, 1);
   print_util_7 (1, 1, -1, 1, 1, 1);
   print_util_7 (1, 1, 1, -1, 1, 1);
   print_util_7 (1, 1, 1, 1, -1, 1);
   print_util_7 (1, 1, 1, 1, 1, -1);

   printf ("\n");

   for (da = -1; da < 32; da++)
       print_util_7 (15, 2, 3, 3, 13, da);

   printf ("\n");
   
   print_util_7 (15, 2, 3, 4, 1, 30);
   print_util_7 (15, 2, 3, 3, 14, 1);
   print_util_7 (15, 2, 4, 2, 1, 1);
   print_util_7 (15, 2, 5, 1, 1, 1);
   print_util_7 (15, 3, 1, 1, 1, 1);
   print_util_7 (16, 1, 1, 1, 1, 1);
   
   printf ("\n");
   
   print_util_8 (15, 2, 3, 3, 13, 1);

   printf ("\nEnd of tests of validation and unit-count functions.\n");
      
   return;   
}

/* Auxiliary print functions */

void print_util_1 (int d, int e)
{
   char buff [11];
   
   if (valid_emperor (d, e))
       strcpy (buff, "Yes");
   else
       strcpy (buff, "No");   
          
   printf ("%5d   %9d   %5s\n", d, e, buff);
   
   return;  
}

void print_util_2 (int d, int e, int n)
{
   char buff [11];
   
   if (valid_nien_hao (d, e, n))
      strcpy (buff, "Yes");
   else
      strcpy (buff, "No");
                 
   printf ("%5d   %5d   %10d   %5s\n", d, e, n, buff);
   
   return;  
}

void print_util_3 (int d, int e, int n, int y)
{
   char buff [11];
   
   if (valid_year_chinese (d, e, n, y))
      strcpy (buff, "Yes");
   else
      strcpy (buff, "No");

   printf ("%5d   %5d   %5d   %6d   %5s\n", d, e, n, y, buff);
   
   return;
}

void print_util_4 (int d, int e, int n, int y)
{
   int m;
   char *cd15 = "CHDYN15.DAT";
   
   m = chinese_months_in_year (d, e, n, y, cd15);
   printf ("%3d   %3d   %2d   %3d   %6d\n", d, e, n, y, m);   
   
   return;  
}

void print_util_5 (int d, int e, int n, int y, int m)
{
   int days;
   char *cd15 = "CHDYN15.DAT";

   days = chinese_days_in_month (d, e, n, y, m, cd15);
   printf ("%3d   %3d   %2d   %3d   %3d   %4d\n", d, e, n, y, m, days);
   
   return;  
}

void print_util_6 (int d, int e, int n, int y)
{
   int days;
   char *cd15 = "CHDYN15.DAT";

   days = chinese_days_in_year (d, e, n, y, cd15);
   printf ("%3d   %3d   %2d   %3d   %4d\n", d, e, n, y, days);
   
   return;  
}

void print_util_7 (int d, int e, int n, int y, int m, int da)
{
   char buff [11];
   char *cd15 = "CHDYN15.DAT";
   int status;
   struct CHI_DATE_INFO cd;

   cd = make_chinese_date (d, e, n, y, m, da);

   status = valid_date_chinese (&cd, cd15);
         
   if (status == 0)
      strcpy (buff, "No");
   else
      {
      if (status == 1)
         strcpy (buff, "Yes");
      else
         {
         if (status == 2)
            strcpy (buff, "No file");
         else
            {
            if (status == 3)
               strcpy (buff, "No rec");
            else
               strcpy (buff, ">ERROR<");   
            }   
         }   
      }

   printf ("%3d   %3d   %3d   %3d   %3d   %3d   %8s\n", 
           d, e, n, y, m, da, buff);
   
   return;
}

void print_util_8 (int d, int e, int n, int y, int m, int da)
{
   char buff [11];
   char *cd15 = "CHDYN16.DAT";
   int status;
   struct CHI_DATE_INFO cd;

   cd = make_chinese_date (d, e, n, y, m, da);

   status = valid_date_chinese (&cd, cd15);
         
   if (status == 0)
      strcpy (buff, "No");
   else
      {
      if (status == 1)
         strcpy (buff, "Yes");
      else
         {
         if (status == 2)
            strcpy (buff, "No file");
         else
            {
            if (status == 3)
               strcpy (buff, "No rec");
            else
               strcpy (buff, ">ERROR<");   
            }   
         }   
      }

   printf ("%3d   %3d   %3d   %3d   %3d   %3d   %8s\n", 
           d, e, n, y, m, da, buff);
   
   return;
}

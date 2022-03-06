/* dtlt_148.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of certain aspects of the Badi version of the Baha'i 
   calendar.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "bahai_2.h" 

void print_util_1 (void);
void print_util_2 (int y, int m, int d);
void print_util_3 (int k, int v, int y);
void print_util_4 (int k, int v, int y, int m, int d);
void print_util_5 (void);
void print_util_6 (int year);
 
void main (void)
{
   int y;
   
   printf ("1. Test of validation of maximum Badi date.\n");
   printf ("---- Badi Date ---   Pass/\n");
   printf ("Ku Va Yr Month Day   Fail\n");
   printf ("-- -- -- ----- ---   ----\n\n");
   print_util_3 (87,  1,  1);          /* Fail on K > 86                 */
   print_util_3 (86, 14,  1);          /* Fail on K=86, V > 13           */
   print_util_3 (86, 13, 12);          /* Fail on K=86, V=13, Y > 11     */
   print_util_3 (86, 13, 11);          /* Pass K=86, V=13, Y=11          */
   print_util_3 (85, 14,  1);          /* Pass K < 86, V > 13, Y < 11    */
   print_util_3 (85, 19, 12);          /* Pass K < 86, V > 13, Y > 11    */
   
   printf ("\n2. Test of validation of Badi dates.\n");
   printf ("----- Badi Date ----   Pass/\n");
   printf ("Ku Va Year Month Day   Fail\n");
   printf ("-- -- ---- ----- ---   ----\n\n");
   print_util_4 ( 0,  1,  1,  1,  1);   /* Fail on Kull-i-Shay < 1       */
   print_util_4 ( 1,  0,  1,  1,  1);   /* Fail on Vahid < 1             */
   print_util_4 ( 1,  1,  0,  1,  1);   /* Fail on year < 1              */
   print_util_4 ( 1,  1,  1,  0,  1);   /* Fail on month < 1             */
   print_util_4 ( 1,  1,  1,  1,  0);   /* Fail on day < 1               */
   print_util_4 (87,  1,  1,  1,  1);   /* Fail on Kull-i-Shay > 87      */
   print_util_4 ( 1, 20,  1,  1,  1);   /* Fail on Vahid > 19            */
   print_util_4 ( 1,  1, 20,  1,  1);   /* Fail on year > 19             */
   print_util_4 ( 1,  1,  1, 21,  1);   /* Fail on month > 20            */
   print_util_4 ( 1,  1,  1,  1, 20);   /* Fail on day > 19              */
   print_util_4 ( 1,  1,  1, 19,  5);   /* Fail on M=19, day>4, common   */
   print_util_4 ( 1,  1,  4, 19,  6);   /* Fail on M=19, day>5, leap     */
   print_util_4 (86, 13, 12,  1,  1);   /* Fail on K=86, V=13, year > 11 */
   print_util_4 (86, 13, 11,  1,  1);   /* Pass date = max date          */
   print_util_4 (85, 19,  1,  1,  1);   /* Pass K < 86, V > 13           */
   print_util_4 (85,  1, 19,  1,  1);   /* Pass K < 86, Y > 11           */
   print_util_4 ( 1,  1,  1,  1,  1);   /* Pass epoch                    */
   print_util_4 ( 1, 19, 19,  1,  1);   /* Pass V=19, Y=19               */
   print_util_4 ( 1, 19, 19, 20, 19);   /* Pass V=19, Y=19, M=20, D=19   */
   print_util_4 ( 1,  1,  1, 19,  4);   /* Pass M=19, D=4, common year   */
   print_util_4 ( 1,  1,  4, 19,  5);   /* Pass M=19, D=5, leap year     */
   
   printf ("\n3. Test of equivalents for selected dates.\n");
   print_util_1 ();
   print_util_2 (1817, 11, 12);      /* Birthday of Bab                */
   print_util_2 (1819, 10, 20);      /* Birthday of Baha'Ullah         */
   print_util_2 (1844,  3, 21);      /* Epoch of calendar              */
   print_util_2 (1844,  5, 23);      /* Declaration of Bab             */
   print_util_2 (1850,  7,  9);      /* Ascension of Bab               */
   print_util_2 (1863,  4, 21);      /* Declaration of Baha'Ullah      */
   print_util_2 (1892,  5, 29);      /* Ascension of Baha'Ullah        */
   print_util_2 (1921, 11, 28);      /* Ascension of 'Abdu'l-Baha      */
   print_util_2 (1930,  4, 21);      /* Sample from "The Baha'i World" */
   print_util_2 (1995,  2, 26);      /* Recent intercalary date        */
   print_util_2 (1995,  3, 20);      /* Recent end of year             */
   print_util_2 (1995,  3, 21);      /* Recent New Year                */
   print_util_2 (32767, 12, 31);     /* Maximum value                  */

   printf ("\n4. Test of Baha'i / Badi year conversions.\n");
   print_util_5 ();
   
   for (y = 0; y < 363; y++)
       print_util_6 (y);
       
   printf ("\n5. Test of names of years within Vahid.\n");
   printf ("Vahid\n");
   printf ("Year     Name\n");
   printf ("-----   ------\n\n");
   
   for (y = 0; y < 21; y++)
       printf ("%5d   %6s\n", y, badi_year_name (y));

   printf ("\nEnd of Badi calendar tests.\n");
          
   return;
}

void print_util_1 (void)
{
   printf ("Gregorian Date    - Baha'i Date -   ---- Badi Date ---\n");
   printf ("Year  Month Day   Year  Month Day   Ku Va Yr Month Day\n");
   printf ("----- ----- ---   ----- ----- ---   -- -- -- ----- ---\n\n");

   return;   
}

void print_util_2 (int y, int m, int d)
{
   double jd;
   struct DATE_INFO gd, b1d;
   struct BADI_DATE b2d;

   gd = make_date (y, m, d);
   jd = date_to_JD0 (&gd);
   b1d = JD0_to_bahai_date (jd);
   b2d = bahai_date_to_badi_date (&b1d);
   printf ("%5d %5d %3d   %5d %5d %3d   %2d %2d %2d %5d %3d\n",
           gd.year, gd.month, gd.day, 
           b1d.year, b1d.month, b1d.day,
           b2d.kull_i_shay, b2d.vahid, b2d.year, b2d.month, b2d.day);

   return;   
}

void print_util_3 (int k, int v, int y)
{
   int status;
   struct BADI_DATE badi;
   
   badi.kull_i_shay = k;
   badi.vahid = v;
   badi.year = y;
   badi.month = 1;
   badi.day = 1;
   
   status = valid_date_badi_max (&badi);

   printf ("%2d %2d %2d %5d %3d   ", 
           badi.kull_i_shay, badi.vahid, badi.year, badi.month, badi.day);
   
   if (status)
      printf ("Pass\n");
   else
      printf ("Fail\n");
      
   return;      
}

void print_util_4 (int k, int v, int y, int m, int d)
{
   int status;
   struct BADI_DATE badi;
   
   badi.kull_i_shay = k;
   badi.vahid = v;
   badi.year = y;
   badi.month = m;
   badi.day = d;
   
   status = valid_date_badi (&badi);

   printf ("%2d %2d %4d %5d %3d   ", 
           badi.kull_i_shay, badi.vahid, badi.year, badi.month, badi.day);
   
   if (status)
      printf ("Pass\n");
   else
      printf ("Fail\n");
      
   return;      
}

void print_util_5 (void)
{
   printf ("--- Input ----                        --- Output ---\n");
   printf ("- Baha'i Date-   ---- Badi Date ---   - Baha'i Date-\n");
   printf ("Year Month Day   Ku Va Yr Month Day   Year Month Day\n");
   printf ("---- ----- ---   -- -- -- ----- ---   ---- ----- ---\n\n");

   return;   
}

void print_util_6 (int year)
{
   struct DATE_INFO b1, b2;
   struct BADI_DATE bd;
   
   b1.year = year;
   b1.month = 1;
   b1.day = 1;
   
   bd = bahai_date_to_badi_date (&b1);
   b2 = badi_date_to_bahai_date (&bd);
   
   printf ("%4d %5d %3d   %2d %2d %2d %5d %3d   %4d %5d %3d   ",
           b1.year, b1.month, b1.day,
           bd.kull_i_shay, bd.vahid, bd.year, bd.month, bd.day,
           b2.year, b2.month, b2.day);
           
   if (!valid_date_badi (&bd))
      printf ("*\n");
   else
      printf ("\n");           
           
   return;        
}

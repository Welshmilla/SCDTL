/* dtlt_076.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
    Tests the routine for number of days of the week (DOWs) in a 
    given month and year.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void print_DOW_1 (int dow, int month, int year);
void print_DOW_7 (int month, int year, int array []);
void print_header_1 (void);
void print_header_7 (void);

void main (void)
{
   int dow, y, month, year;
   int num_dows [7];
   int year_greg [14] = {1809, 1810, 1811, 1817, 1818, 1819, 1825,
                         1832, 1844, 1856, 1868, 1880, 1892, 1916};
   int year_julian [14] = {1486, 1487, 1493, 1494, 1489, 1490, 1485,
                           1492, 1476, 1488, 1472, 1400, 1496, 1480};
   printf ("Test of number of days in the week for a given month and year.\n");
   printf ("\n1. Test of range of day of week index.\n\n");
   print_header_1 ();
   
   for (dow = -1; dow < 8; dow++)
       print_DOW_1 (dow, 12, 1994);

   printf ("\n2. Test of range of month.\n\n");
   print_header_1 ();
   
   for (month = 0; month < 14; month++)
       print_DOW_1 ((month % 7), month, 1994);

   printf ("\n3. Test of October 1582 - special case.\n\n");
   print_header_1 ();

   for (dow = 0; dow < 7; dow++)
       print_DOW_1 (dow, 10, 1582);
       
   printf ("\n4. Test of routine for all 14 year types, Gregorian.\n\n");
   print_header_7 ();

   for (y = 0; y < 14; y++)
       {
       year = year_greg [y];
       for (month = 1; month < 13; month++)
           {
           for (dow = 0; dow < 7; dow++)
               num_dows [dow] = number_of_DOWs_in_month (dow, month, year);
               
           print_DOW_7 (month, year, num_dows);
           }
           
       printf ("\n");    
       }
       
   printf ("\n5. Test of routine for all 14 year types, Julian.\n\n");
   print_header_7 ();

   for (y = 0; y < 14; y++)
       {
       year = year_julian [y];
       for (month = 1; month < 13; month++)
           {
           for (dow = 0; dow < 7; dow++)
               num_dows [dow] = number_of_DOWs_in_month (dow, month, year);
               
           print_DOW_7 (month, year, num_dows);
           }
           
       printf ("\n");    
       }     
       
   printf ("\nEnd of test of number of days in the week.\n");
          
   return;          
}

/* Print utility routines for main () */

void print_header_1 (void)
{
   printf ("Month   Year   Day of Week   Number\n");
   printf ("-----   ----   -----------   ------\n\n");
   
   return;
}

void print_header_7 (void)
{
   printf ("               ----- Number of DOWs ------\n");
   printf ("Month   Year   Sun Mon Tue Wed Thu Fri Sat\n");
   printf ("-----   ----   --- --- --- --- --- --- ---\n\n");
   
   return;
}

void print_DOW_1 (int dow, int month, int year)
{
   int n;
   
   n = number_of_DOWs_in_month (dow, month, year);
   printf ("%5d   %4d   %11s   %3d\n",
           month, year, day_of_week_name (dow), n);

   return;
}

void print_DOW_7 (int month, int year, int array [])
{
   printf ("%5d   %4d   %3d %3d %3d %3d %3d %3d %3d\n",
           month, year, array [0], array [1], array [2], 
           array [3], array [4], array [5], array [6]);

   return;
}

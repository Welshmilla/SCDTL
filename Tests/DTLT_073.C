/* dtlt_073.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
    Tests the routine for Nth day of the week for a given month and year.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void print_date (int n, int dow_index, int month, int year);
void print_header (void);

void main (void)
{
   int n, dow, month, year, y;
   int years_greg [14] = {1809, 1810, 1822, 1823, 1829, 1830, 1831,
                          1832, 1844, 1856, 1868, 1880, 1892, 1916};
                          
   int years_julian [14] = {1486, 1487, 1493, 1494, 1489, 1490, 1485,
                            1492, 1476, 1488, 1472, 1400, 1496, 1480};
   
   printf ("Test of Nth day of the week for given month and year.\n");
   printf ("\n1. Test of validity for range of N, December 1994.\n\n");
   print_header ();
   
   for (n = 0; n < 7; n++)
       print_date (n, DOW_THURSDAY, 12, 1994);
       
   printf ("\n2. Test of validity for range of DOW, December 1994.\n\n");
   print_header ();
   
   for (dow = -1; dow < 8; dow++)
       print_date (1, dow, 12, 1994);
       
   printf ("\n3. Test of validity for range of month, 1994.\n\n");
   print_header ();
   
   for (month = 0; month < 14; month++)
       print_date (4, DOW_SUNDAY, month, 1994);
       
   printf ("\n4. Test of perpetual calendar, selected years, Gregorian.\n");

   for (y = 0; y < 14; y++)
       {
       year = years_greg [y];
       printf ("\nYear %4d, perpetual calendar type %2d.\n\n", year, (y + 1));
       print_header ();
   
       for (month = 1; month < 13; month++)
           {
           for (dow = 0; dow < 7; dow++)
               {
               for (n = 1; n < 6; n++)
                   print_date (n, dow, month, year);
               }
               
           printf ("\n");
           }
           
       printf ("\n");    
       }
       
   printf ("\n5. Test of perpetual calendar, selected years, Julian.\n");

   for (y = 0; y < 14; y++)
       {
       year = years_julian [y];
       printf ("\nYear %4d, perpetual calendar type %2d.\n\n", year, (y + 1));
       print_header ();
   
       for (month = 1; month < 13; month++)
           {
           for (dow = 0; dow < 7; dow++)
               {
               for (n = 1; n < 6; n++)
                   print_date (n, dow, month, year);
               }
               
           printf ("\n");
           }
           
       printf ("\n");    
       }

/*
   October 1582 contains the Julian/Gregorian calendar boundary. For dates
   01 JAN 1582 to 04 OCT 1582, the perpetual calendar is calendar 2, for
   dates 15 OCT 1582 to 31 DEC 1582, the perpetual calendar is calendar 6.
   October 1582 had only 21 days. The maximum value of N for any DOW is
   therefore 3, in this one case. 
*/
       
   printf ("\n6. Test of October 1582 - special case.\n");
   print_header ();
   
   year = 1582;
   month = 10;
   
   for (dow = 0; dow < 7; dow++)
       {
       for (n = 1; n < 6; n++)
           print_date (n, dow, month, year);
       }

   printf ("\n\n");
   printf ("End of test of Nth day of the week for given month and year.\n");

   return;          
}

/* Print utility routines for main () */

void print_header (void)
{
   printf ("                                 ------- Date -----\n");
   printf ("N   Day of Week   Month   Year   Year   Month   Day\n");
   printf ("-   -----------   -----   ----   ----   -----   ---\n\n");
   
   return;
}

void print_date (int n, int dow_index, int month, int year)
{
   struct DATE_INFO date;
   
   date = Nth_DOW_of_month (n, dow_index, month, year);
   printf ("%d   %11s   %5d   %4d   %4d   %5d   %3d\n",
           n, day_of_week_name (dow_index), month, year, 
           date.year, date.month, date.day);

   return;
}

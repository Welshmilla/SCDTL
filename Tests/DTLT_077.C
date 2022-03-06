/* dtlt_077.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
    Tests the routine for day of the week closest to a given date.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void print_date (int dow_index, struct DATE_INFO *date_in);
void print_header (void);

void main (void)
{
   int dow, y;
   int year_greg [14] = {1809, 1810, 1811, 1817, 1818, 1819, 1825,
                         1832, 1844, 1856, 1868, 1880, 1892, 1916};
                         
   int year_julian [14] = {1486, 1487, 1493, 1494, 1489, 1490, 1485,
                           1492, 1476, 1488, 1472, 1400, 1496, 1480};
   struct DATE_INFO date;

   printf ("Test of DOW closest to date routine.\n\n");
   printf ("\n1. Test of validity for range of DOW, 30 November 1994.\n\n");
   print_header ();
   
   date = make_date (1994, 11, 30);
   for (dow = -1; dow < 8; dow++)
       print_date (dow, &date);
   
   printf ("\n2. Test of Advent Sunday for 14 year types, Gregorian.\n\n");
   print_header ();
   
   for (y = 0; y < 14; y++)
       {
       date = make_date ((year_greg [y]), 11, 30);
       print_date (DOW_SUNDAY, &date);
       }
       
   printf ("\n3. Test of Advent Sunday for 14 year types, Julian.\n\n");
   print_header ();
   
   for (y = 0; y < 14; y++)
       {
       date = make_date ((year_julian [y]), 11, 30);
       print_date (DOW_SUNDAY, &date);
       }    
       
   printf ("\n4. Test of each DOW as 01 JAN for all 7 dow indices, Greg.\n\n");
   print_header ();
   
   for (y = 0; y < 7; y++)
       {
       date = make_date ((year_greg [y]), 1, 1);
       
       for (dow = 0; dow < 7; dow++)
           print_date (dow, &date);
           
       printf ("\n");     
       }
       
   printf ("\n5. Test of each DOW as 01 JAN for all 7 dow indices, Juln.\n\n");
   print_header ();
   
   for (y = 0; y < 7; y++)
       {
       date = make_date ((year_julian [y]), 1, 1);
       
       for (dow = 0; dow < 7; dow++)
           print_date (dow, &date);
           
       printf ("\n");     
       }    

/*
   October 1582 contains the Julian/Gregorian calendar boundary. The
   date of 04 OCT 1582 is a Thursday. Thus, the closest DOW's are:
   
   Index DOW       Closest Date
   ----- --------  ------------
   
   0     Sunday    17 OCT
   1     Monday    01 OCT
   2     Tuesday   02 OCT
   3     Wednesday 03 OCT
   4     Thursday  04 OCT
   5     Friday    15 OCT
   6     Saturday  16 OCT
*/
       
   printf ("\n6. Test of October 1582 - special case.\n\n");
   print_header ();

   date = make_date (1582, 10, 4);
      
   for (dow = 0; dow < 7; dow++)
       print_date (dow, &date);
       
   printf ("\nEnd of DOW closest to date routine tests.\n");
       
   return;          
}

/* Print utility routines for main () */

void print_header (void)
{
   printf ("              -- Date In  --   -- Date Out --\n");
   printf ("Day of Week   Year Month Day   Year Month Day\n");
   printf ("-----------   ---- ----- ---   ---- ----- ---\n\n");
   
   return;
}

void print_date (int dow_index, struct DATE_INFO *date_in)
{
   struct DATE_INFO date;
   
   date = DOW_closest_to_date (dow_index, date_in);
   printf ("%11s   %4d %5d %3d   %4d %5d %3d\n",
           day_of_week_name (dow_index), 
           date_in->year, date_in->month, date_in->day,
           date.year, date.month, date.day);

   return;
}

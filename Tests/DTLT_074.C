/* dtlt_074.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
    Tests the routine for Nth day of the week on or after a given date.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_4.h"

void print_date (int n, int dow_index, struct DATE_INFO *date_in);
void print_header (void);

void main (void)
{
   int n, dow, y;
   int year_greg [14] = {1809, 1810, 1811, 1817, 1818, 1819, 1825,
                         1832, 1844, 1856, 1868, 1880, 1892, 1916};
   int year_julian [14] = {1486, 1487, 1493, 1494, 1489, 1490, 1485,
                           1492, 1476, 1488, 1472, 1400, 1496, 1480};
   struct DATE_INFO date;
   
   printf ("Test of Nth day of the week after a given date.\n\n");
   printf ("\n1. Test of validity for range of N, 01 December 1994.\n\n");
   print_header ();
   
   date = make_date (1994, 12, 1);
   for (n = 0; n < 7; n++)
       print_date (n, DOW_THURSDAY, &date);
       
   printf ("\n2. Test of validity for range of DOW, 01 December 1994.\n\n");
   print_header ();
   
   date = make_date (1994, 12, 1);
   for (dow = -1; dow < 8; dow++)
       print_date (2, dow, &date);
   
   printf ("\n3. Test of production of 01 JAN for 14 year types, Greg.\n\n");
   print_header ();
   
   for (y = 0; y < 14; y++)
       {
       date = make_date ((year_greg [y] - 1), 12, 31);
       print_date (1, (y % 7), &date);
       }
       
   printf ("\n4. Test of production of 01 JAN for 14 year types, Juln.\n\n");
   print_header ();
   
   for (y = 0; y < 14; y++)
       {
       date = make_date ((year_julian [y] - 1), 12, 31);
       print_date (1, (y % 7), &date);
       }    
       
   printf ("\n5. Test of production of 31 DEC for 14 year types, Greg.\n\n");
   print_header ();
   
/* Common years */
   
   for (y = 0; y < 7; y++)
       {
       date = make_date ((year_greg [y]), 1, 1);
       print_date (53, (y % 7), &date);
       }
       
/* Leap years */
       
   for (y = 7; y < 14; y++)
       {
       date = make_date ((year_greg [y]), 1, 1);
       dow = (y % 7) + 1;
       
       if (dow == 7)
          dow = 0;
          
       print_date (53, dow, &date);
       }
       
   printf ("\n6. Test of production of 31 DEC for 14 year types, Juln.\n\n");
   print_header ();
   
/* Common years */
   
   for (y = 0; y < 7; y++)
       {
       date = make_date ((year_julian [y]), 1, 1);
       print_date (53, (y % 7), &date);
       }
       
/* Leap years */
       
   for (y = 7; y < 14; y++)
       {
       date = make_date ((year_julian [y]), 1, 1);
       dow = (y % 7) + 1;
       
       if (dow == 7)
          dow = 0;
          
       print_date (53, dow, &date);
       }    

/*
   October 1582 contains the Julian/Gregorian calendar boundary. The 
   order of the results for this test is:
   
   Index  DOW        Result Date
   -----  --------   -----------
   
     0    Sunday     17 OCT 1582
     1    Monday     01 OCT 1582
     2    Tuesday    02 OCT 1582
     3    Wednesday  03 OCT 1582
     4    Thursday   04 OCT 1582
     5    Friday     15 OCT 1582
     6    Saturday   16 OCT 1582
*/

   printf ("\n7. Test October 1582 - special case.\n\n");
   print_header ();
   
   date = make_date (1582, 10, 1);
   for (dow = 0; dow < 7; dow++)
       print_date (1, dow, &date);

   printf ("\nEnd of tests of Nth day of the week after a given date.\n");
   
   return;          
}

/* Print utility routines for main () */

void print_header (void)
{
   printf ("                  -- Date In  --   -- Date Out --\n");
   printf ("N   Day of Week   Year Month Day   Year Month Day\n");
   printf ("-   -----------   ---- ----- ---   ---- ----- ---\n\n");
   
   return;
}

void print_date (int n, int dow_index, struct DATE_INFO *date_in)
{
   struct DATE_INFO date;
   
   date = Nth_DOW_after_date (n, dow_index, date_in);
   printf ("%d   %11s   %4d %5d %3d   %4d %5d %3d\n",
           n, day_of_week_name (dow_index), 
           date_in->year, date_in->month, date_in->day,
           date.year, date.month, date.day);

   return;
}

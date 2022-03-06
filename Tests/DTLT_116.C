/* dtlt_116.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the date and day calculation functions for the Martian calendar. 
   
*/

#include <stdio.h>
#include "mars_2.h" 

void print_util_1 (void);
void print_util_2 (int y1, int m1, int d1, int y2, int m2, int d2);
void print_util_3 (double n, int y2, int m2, int d2);
void print_util_4 (double n, int y2, int m2, int d2);

void main (void)
{
   printf ("Test of date and day Martian calendar calculation functions.\n");
   
   printf ("\n1. Test of days between dates.\n");
   print_util_1 ();
   
   print_util_2 (1, 1, 1, 1, 1, 1);
   print_util_2 (2, 1, 1, 1, 1, 1);
   print_util_2 (3, 1, 1, 1, 1, 1);
   print_util_2 (4, 1, 1, 1, 1, 1);
   print_util_2 (5, 1, 1, 1, 1, 1);
   print_util_2 (6, 1, 1, 1, 1, 1);
   print_util_2 (7, 1, 1, 1, 1, 1);
   print_util_2 (8, 1, 1, 1, 1, 1);
   print_util_2 (9, 1, 1, 1, 1, 1);
   printf ("\n");   
   print_util_2 (1, 1, 1, 1,  1,  2);
   printf ("\n");
   print_util_2 (2, 1, 1, 1, 12, 56);
   print_util_2 (2, 1, 1, 2,  1, 1);
   print_util_2 (2, 1, 1, 2,  1, 2);
   printf ("\n");
   print_util_2 (3, 1, 1, 2, 12, 55);
   print_util_2 (3, 1, 1, 3,  1, 1);
   print_util_2 (3, 1, 1, 3,  1, 2);
   printf ("\n");
   print_util_2 (1001, 1, 1, 1, 1, 1);
   print_util_2 (2001, 1, 1, 1, 1, 1);
   print_util_2 (3001, 1, 1, 1, 1, 1);
   print_util_2 (4001, 1, 1, 1, 1, 1);
   print_util_2 (5001, 1, 1, 1, 1, 1);
   print_util_2 (6001, 1, 1, 1, 1, 1);
   print_util_2 (7001, 1, 1, 1, 1, 1);
   print_util_2 (8001, 1, 1, 1, 1, 1);
   print_util_2 (9001, 1, 1, 1, 1, 1);
   print_util_2 (10001, 1, 1, 1, 1, 1);
   print_util_2 (11001, 1, 1, 1, 1, 1);
   print_util_2 (12001, 1, 1, 1, 1, 1);
   print_util_2 (13001, 1, 1, 1, 1, 1);
   print_util_2 (14001, 1, 1, 1, 1, 1);
   print_util_2 (15001, 1, 1, 1, 1, 1);
   print_util_2 (16001, 1, 1, 1, 1, 1);
   print_util_2 (17001, 1, 1, 1, 1, 1);
   print_util_2 (18001, 1, 1, 1, 1, 1);
   print_util_2 (19001, 1, 1, 1, 1, 1);
   print_util_2 (20001, 1, 1, 1, 1, 1);
   print_util_2 (21001, 1, 1, 1, 1, 1);
   print_util_2 (22001, 1, 1, 1, 1, 1);
   print_util_2 (23001, 1, 1, 1, 1, 1);
   print_util_2 (24001, 1, 1, 1, 1, 1);
   print_util_2 (25001, 1, 1, 1, 1, 1);
   print_util_2 (26001, 1, 1, 1, 1, 1);
   print_util_2 (27001, 1, 1, 1, 1, 1);
   print_util_2 (28001, 1, 1, 1, 1, 1);
   print_util_2 (29001, 1, 1, 1, 1, 1);
   print_util_2 (30001, 1, 1, 1, 1, 1);
   print_util_2 (31001, 1, 1, 1, 1, 1);
   print_util_2 (32001, 1, 1, 1, 1, 1);
   print_util_2 (32767, 12, 56, 1, 1, 1);
   
   printf ("\n2. Test of date N days after date.\n");
   print_util_1 ();

   print_util_3 (-1.0, 3, 1, 1);
   print_util_3 ( 0.0, 3, 1, 1);
   print_util_3 ( 1.0, 3, 1, 1);
   printf ("\n");
   print_util_3 (-1.0, 2, 1, 1);
   print_util_3 ( 0.0, 2, 1, 1);
   print_util_3 ( 1.0, 2, 1, 1);
   printf ("\n");
   print_util_3 (0.0, 1, 1, 1);
   print_util_3 (668.0, 1, 1, 1); 
   print_util_3 (1337.0, 1, 1, 1);
   print_util_3 (2005.0, 1, 1, 1);
   print_util_3 (2674.0, 1, 1, 1);
   print_util_3 (3343.0, 1, 1, 1);
   print_util_3 (4011.0, 1, 1, 1);
   print_util_3 (4680.0, 1, 1, 1);
   print_util_3 (5349.0, 1, 1, 1);
   printf ("\n");
   print_util_3 (100.0, 32767, 12, 56);
   print_util_3 (-100.0, 1, 1, 1);

   printf ("\n3. Test of date N days before date.\n");
   print_util_1 ();

   print_util_4 (-1.0, 2, 1, 1);
   print_util_4 ( 0.0, 2, 1, 1);
   print_util_4 ( 1.0, 2, 1, 1);
   printf ("\n");
   print_util_4 (-1.0, 3, 1, 1);
   print_util_4 ( 0.0, 3, 1, 1);
   print_util_4 ( 1.0, 3, 1, 1);
   printf ("\n");
   print_util_4 (0.0, 1, 1, 1);
   print_util_4 (668.0, 2, 1, 1); 
   print_util_4 (1337.0, 3, 1, 1);
   print_util_4 (2005.0, 4, 1, 1);
   print_util_4 (2674.0, 5, 1, 1);
   print_util_4 (3343.0, 6, 1, 1);
   print_util_4 (4011.0, 7, 1, 1);
   print_util_4 (4680.0, 8, 1, 1);
   print_util_4 (5349.0, 9, 1, 1);
   printf ("\n");
   print_util_4 (-100.0, 32767, 12, 56);
   print_util_4 (100.0, 1, 1, 1);

   printf ("\nEnd of Martian calendar date and day function tests.\n");
 
   return;   
}

void print_util_1 (void)
{
   printf ("------ Date 1 ----------   ------ Date 2 ----------\n");
   printf ("Year  Mo Da   Martian Da   Year  Mo Da   Martian Da");
   printf ("   Difference\n");
   printf ("----- -- --   ----------   ----- -- --   ----------");
   printf ("   ----------\n\n");
   
   return;
}

void print_util_2 (int y1, int m1, int d1, int y2, int m2, int d2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1, date2;
   
   date1.year = y1;
   date1.month = m1;
   date1.day = d1;
   
   date2.year = y2;
   date2.month = m2;
   date2.day = d2;

   jd1 = martian_date_to_MD0 (&date1);
   jd2 = martian_date_to_MD0 (&date2);   
   diff = days_between_martian_dates (&date1, &date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

void print_util_3 (double n, int y1, int m1, int d1)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1, date2;
   
   date1.year = y1;
   date1.month = m1;
   date1.day = d1;
   
   date2 = martian_date_N_days_after_date (n, &date1);
   jd1 = martian_date_to_MD0 (&date1);
   jd2 = martian_date_to_MD0 (&date2);   
   diff = jd2 - jd1;

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

void print_util_4 (double n, int y2, int m2, int d2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1, date2;
   
   date2.year = y2;
   date2.month = m2;
   date2.day = d2;
   
   date1 = martian_date_N_days_before_date (n, &date2);
   jd1 = martian_date_to_MD0 (&date1);
   jd2 = martian_date_to_MD0 (&date2);   
   diff = jd2 - jd1;

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

/* dtlt_056.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the date and day calculation functions for the Jewish 
   calendar system.
   
*/

#include <stdio.h>
#include "jewish_2.h"

void print_util_1 (void);
void print_util_2 (int y1, int m1, int d1, int y2, int m2, int d2);
void print_util_3 (struct DATE_INFO *date2);
void print_util_4 (struct DATE_INFO *date2);
void print_util_5 (double n, int y2, int m2, int d2);
void print_util_6 (double n, int y2, int m2, int d2);

void main (void)
{
   double jd;  
   struct DATE_INFO date1;
   
   printf ("Test of date and day Jewish calendar calculation functions.\n");
   printf ("1. Test of date today.\n");

   date1 = jewish_date_today ();
   printf ("Year : %d   Month : %02d   Day : %02d\n",
           date1.year, date1.month, date1.day);
           
   printf ("\n2. Test of days between dates.\n");
   print_util_1 ();
   
   print_util_2 (5702, 1, 1, 5701, 12, 29);  /* +1 day */
   print_util_2 (5702, 1, 1, 5702,  1,  1);  /*  0 day */
   print_util_2 (5702, 1, 1, 5702,  1,  2);  /* -1 day */
   
   printf ("\n");
   print_util_2 (5702, 1, 1, 5701, 1, 1);  /* 1 year = 354 days */
   print_util_2 (5703, 1, 1, 5702, 1, 1);  /* 1 year = 355 days */
   print_util_2 (5704, 1, 1, 5703, 1, 1);  /* 1 year = 383 days */
   
   printf ("\n");
   
/* Difference = the offset of the Jewish calendar from JD# 0, = 347998 */
   
   date1 = jewish_date_today ();
   print_util_2 (date1.year, date1.month, date1.day, 1, 1, 1);
   
   printf ("\n3. Test days since date.\n");
   print_util_1 ();

/* Difference since yesterday = +1 */

   date1 = jewish_date_today ();
   jd = jewish_date_to_JD0 (&date1);
   jd -= 1.0;
   date1 = JD0_to_jewish_date (jd);
   print_util_3 (&date1);

/* Difference since today = 0 */
   
   date1 = jewish_date_today ();
   print_util_3 (&date1);
 
/* Difference since tomorrow = -1 */
   
   date1 = jewish_date_today ();
   jd = jewish_date_to_JD0 (&date1);
   jd += 1.0;
   date1 = JD0_to_jewish_date (jd);
   print_util_3 (&date1);   
 
/* Difference = JD# of today - offset 347998 */
 
   date1.year = 1;
   date1.month = 1;
   date1.day = 1;
   print_util_3 (&date1);
   
   printf ("\n4. Test days until date.\n");
   print_util_1 ();

/* Difference until yesterday = -1 */

   date1 = jewish_date_today ();
   jd = jewish_date_to_JD0 (&date1);
   jd -= 1.0;
   date1 = JD0_to_jewish_date (jd);
   print_util_4 (&date1);

/* Difference until today = 0 */
   
   date1 = jewish_date_today ();
   print_util_4 (&date1);
 
/* Difference until tomorrow = +1 */
   
   date1 = jewish_date_today ();
   jd = jewish_date_to_JD0 (&date1);
   jd += 1.0;
   date1 = JD0_to_jewish_date (jd);
   print_util_4 (&date1);   
 
/* Difference = -(JD# of today - offset 347998) */
 
   date1.year = 1;
   date1.month = 1;
   date1.day = 1;
   print_util_4 (&date1);   

   printf ("\n5. Test of date N days after date.\n");
   print_util_1 ();

   print_util_5 (-1.0, 5702, 1, 1);  /* 5701 12 29 */
   print_util_5 ( 0.0, 5702, 1, 1);  /* 5702 01 01 */
   print_util_5 ( 1.0, 5702, 1, 1);  /* 5701 01 02 */
 
   print_util_5 (354.0, 5701, 1, 1);  /* 5702 01 01 */
   print_util_5 (355.0, 5702, 1, 1);  /* 5703 01 01 */
   print_util_5 (383.0, 5703, 1, 1);  /* 5704 01 01 */

/* Date = today when N = JD# of today less offset of Jewish calendar */

   date1 = jewish_date_today ();
   jd = jewish_date_to_JD0 (&date1);
   jd -= 347998.0;  
   print_util_5 (jd, 1, 1, 1);
   
   printf ("\n6. Test of date N days before date.\n");
   print_util_1 ();

   print_util_6 (-1.0, 5702, 1, 1);  /* 5702 01 02 */
   print_util_6 ( 0.0, 5702, 1, 1);  /* 5702 01 01 */
   print_util_6 ( 1.0, 5702, 1, 1);  /* 5701 12 29 */
 
   print_util_6 (354.0, 5702, 1, 1);  /* 5701 01 01 */
   print_util_6 (355.0, 5703, 1, 1);  /* 5702 01 01 */
   print_util_6 (383.0, 5704, 1, 1);  /* 5703 01 01 */

/* 
   Date = A.M. 1 Tishri 1 when N = JD# of today less offset 
   of Jewish calendar from Julian Day number 0.
*/

   date1 = jewish_date_today ();
   jd = jewish_date_to_JD0 (&date1);
   jd -= 347998.0;
   date1 = jewish_date_today ();
   print_util_6 (jd, date1.year, date1.month, date1.day);

   printf ("\nEnd of Jewish calendar date and day function tests.\n");
 
   return;   
}

void print_util_1 (void)
{
   printf ("------ Date 1 ----------   ------ Date 2 ----------\n");
   printf ("Year  Mo Da   Julian Day   Year  Mo Da   Julian Day");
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

   jd1 = jewish_date_to_JD0 (&date1);
   jd2 = jewish_date_to_JD0 (&date2);   
   diff = days_between_jewish_dates (&date1, &date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

void print_util_3 (struct DATE_INFO *date2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1;
   
   date1 = jewish_date_today ();
   jd1 = jewish_date_to_JD0 (&date1);
   jd2 = jewish_date_to_JD0 (date2);   
   diff = days_since_jewish_date (date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2->year, date2->month, date2->day, jd2, diff);
           
   return;          
}

void print_util_4 (struct DATE_INFO *date2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1;
   
   date1 = jewish_date_today ();
   jd1 = jewish_date_to_JD0 (&date1);
   jd2 = jewish_date_to_JD0 (date2);   
   diff = days_until_jewish_date (date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2->year, date2->month, date2->day, jd2, diff);
           
   return;          
}

void print_util_5 (double n, int y1, int m1, int d1)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1, date2;
   
   date1.year = y1;
   date1.month = m1;
   date1.day = d1;
   
   date2 = jewish_date_N_days_after_date (n, &date1);
   jd1 = jewish_date_to_JD0 (&date1);
   jd2 = jewish_date_to_JD0 (&date2);   
   diff = jd1 - jd2;

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

void print_util_6 (double n, int y2, int m2, int d2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1, date2;
   
   date2.year = y2;
   date2.month = m2;
   date2.day = d2;
   
   date1 = jewish_date_N_days_before_date (n, &date2);
   jd1 = jewish_date_to_JD0 (&date1);
   jd2 = jewish_date_to_JD0 (&date2);   
   diff = jd1 - jd2;

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

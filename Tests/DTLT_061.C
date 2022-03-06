/* dtlt_061.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the date and day calculation functions for the Indian civil  
   calendar system.
   
*/

#include <stdio.h>
#include "india_2.h"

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
   
   printf ("Test of date and day Indian calendar calculation functions.\n");
   printf ("1. Test of date today.\n");

   date1 = indian_date_today ();
   printf ("Year : %d   Month : %02d   Day : %02d\n",
           date1.year, date1.month, date1.day);
           
   printf ("\n2. Test of days between dates.\n");
   print_util_1 ();
   
   print_util_2 (1660, 1, 1, 1659, 12, 30);  /* +1 day */
   print_util_2 (1660, 1, 1, 1660,  1,  1);  /*  0 day */
   print_util_2 (1660, 1, 1, 1660,  1,  2);  /* -1 day */
   
   print_util_2 (1662, 2, 1, 1662,  1, 31);  /* +1 day, 1662 is leap */
   print_util_2 (1662, 2, 1, 1662,  2,  1);  /*  0 day */
   print_util_2 (1662, 2, 1, 1662,  2,  2);  /* -1 day */
   
   print_util_2 (1663, 1, 1, 1662, 12, 30);  /* +1 day */
   print_util_2 (1663, 1, 1, 1663,  1,  1);  /*  0 day */
   print_util_2 (1663, 1, 1, 1663,  1,  2);  /* -1 day */
   
   printf ("\n");
   print_util_2 (1661, 1, 1, 1660, 1, 1);  /* common year = 365 days */
   print_util_2 (1662, 1, 1, 1661, 1, 1);  /* common year = 365 days */
   print_util_2 (1663, 1, 1, 1662, 1, 1);  /* leap   year = 366 days */
   print_util_2 (1664, 1, 1, 1663, 1, 1);  /* common year = 365 days */ 
   print_util_2 (1665, 1, 1, 1664, 1, 1);  /* common year = 365 days */ 
   
   printf ("\n");

/* Difference = the offset of the Indian calendar from JD# 0, = 1749995 */
   
   date1 = indian_date_today ();
   print_util_2 (date1.year, date1.month, date1.day, 1, 1, 1);
   
   printf ("\n3. Test days since date.\n");
   print_util_1 ();

/* Difference since yesterday = +1 */

   date1 = indian_date_today ();
   jd = indian_date_to_JD0 (&date1);
   jd -= 1.0;
   date1 = JD0_to_indian_date (jd);
   print_util_3 (&date1);

/* Difference since today = 0 */
   
   date1 = indian_date_today ();
   print_util_3 (&date1);
 
/* Difference since tomorrow = -1 */
   
   date1 = indian_date_today ();
   jd = indian_date_to_JD0 (&date1);
   jd += 1.0;
   date1 = JD0_to_indian_date (jd);
   print_util_3 (&date1);   
 
/* Difference = JD# of today - offset 1749995 */
 
   date1.year = 1;
   date1.month = 1;
   date1.day = 1;
   print_util_3 (&date1);
   
   printf ("\n4. Test days until date.\n");
   print_util_1 ();

/* Difference until yesterday = -1 */

   date1 = indian_date_today ();
   jd = indian_date_to_JD0 (&date1);
   jd -= 1.0;
   date1 = JD0_to_indian_date (jd);
   print_util_4 (&date1);

/* Difference until today = 0 */
   
   date1 = indian_date_today ();
   print_util_4 (&date1);
 
/* Difference until tomorrow = +1 */
   
   date1 = indian_date_today ();
   jd = indian_date_to_JD0 (&date1);
   jd += 1.0;
   date1 = JD0_to_indian_date (jd);
   print_util_4 (&date1);   
 
/* Difference = -(JD# of today - offset 1749995) */
 
   date1.year = 1;
   date1.month = 1;
   date1.day = 1;
   print_util_4 (&date1);   

   printf ("\n5. Test of date N days after date.\n");
   print_util_1 ();

   print_util_5 (-1.0, 1661, 2, 1);  /* 1661 01 30, 1661 is common */
   print_util_5 ( 0.0, 1661, 2, 1);  /* 1661 02 01 */
   print_util_5 ( 1.0, 1661, 2, 1);  /* 1661 02 02 */
   
   printf ("\n");
   
   print_util_5 (-1.0, 1662, 2, 1);  /* 1662 01 31, 1662 is leap */
   print_util_5 ( 0.0, 1662, 2, 1);  /* 1662 02 01 */
   print_util_5 ( 1.0, 1662, 2, 1);  /* 1662 02 02 */
   
   printf ("\n");
   
   print_util_5 (-1.0, 1733, 1, 1);  /* 1732 12 30 */
   print_util_5 ( 0.0, 1733, 1, 1);  /* 1733 01 01 */
   print_util_5 ( 1.0, 1733, 1, 1);  /* 1733 01 02 */
 
   print_util_5 (365.0, 1661, 1, 1);  /* 1662 01 01, 1661 is common   */
   print_util_5 (366.0, 1662, 1, 1);  /* 1663 01 01, 1662 is leap     */

/* Date = today when N = JD# of today less offset of Indian calendar */

   date1 = indian_date_today ();
   jd = indian_date_to_JD0 (&date1);
   jd -= 1749995.0;  
   print_util_5 (jd, 1, 1, 1);
   
   printf ("\n6. Test of date N days before date.\n");
   print_util_1 ();

   print_util_6 (-1.0, 1660, 2, 1);  /* 1660 02 02 */
   print_util_6 ( 0.0, 1660, 2, 1);  /* 1660 02 01 */
   print_util_6 ( 1.0, 1660, 2, 1);  /* 1660 01 30, 1660 is common */
   
   print_util_6 (-1.0, 1662, 2, 1);  /* 1662 02 02 */
   print_util_6 ( 0.0, 1662, 2, 1);  /* 1662 02 01 */
   print_util_6 ( 1.0, 1662, 2, 1);  /* 1662 01 31, 1662 is leap   */
 
   print_util_6 (365.0, 1661, 1, 1);  /* 1660 01 01, 1660 is common */
   print_util_6 (366.0, 1663, 1, 1);  /* 1662 01 01, 1662 is leap   */

/* 
   Date = Saka Era 1 Caitra 1 when N = JD# of today less offset 
   of Indian calendar from Julian Day number 0.
*/

   date1 = indian_date_today ();
   jd = indian_date_to_JD0 (&date1);
   jd -= 1749995.0;
   date1 = indian_date_today ();
   print_util_6 (jd, date1.year, date1.month, date1.day);

   printf ("\nEnd of Indian calendar date and day function tests.\n");
 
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

   jd1 = indian_date_to_JD0 (&date1);
   jd2 = indian_date_to_JD0 (&date2);   
   diff = days_between_indian_dates (&date1, &date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

void print_util_3 (struct DATE_INFO *date2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1;
   
   date1 = indian_date_today ();
   jd1 = indian_date_to_JD0 (&date1);
   jd2 = indian_date_to_JD0 (date2);   
   diff = days_since_indian_date (date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2->year, date2->month, date2->day, jd2, diff);
           
   return;          
}

void print_util_4 (struct DATE_INFO *date2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1;
   
   date1 = indian_date_today ();
   jd1 = indian_date_to_JD0 (&date1);
   jd2 = indian_date_to_JD0 (date2);   
   diff = days_until_indian_date (date2);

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
   
   date2 = indian_date_N_days_after_date (n, &date1);
   jd1 = indian_date_to_JD0 (&date1);
   jd2 = indian_date_to_JD0 (&date2);   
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
   
   date1 = indian_date_N_days_before_date (n, &date2);
   jd1 = indian_date_to_JD0 (&date1);
   jd2 = indian_date_to_JD0 (&date2);   
   diff = jd1 - jd2;

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

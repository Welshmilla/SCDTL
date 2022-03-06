/* dtlt_068.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of Egyptian Coptic calendar date and day functions.

   References are to O. L. Harvey, "Calendar Conversions By Way of the
   Julian Day Number", American Philosophical Society, Philadelphia, 1983.
   
*/

#include <stdio.h>
#include "coptic_2.h"

void print_util_1 (void);
void print_util_2 (int y1, int m1, int d1, int y2, int m2, int d2);
void print_util_3 (struct DATE_INFO *date2);
void print_util_4 (struct DATE_INFO *date2);
void print_util_5 (double n, int y2, int m2, int d2);
void print_util_6 (double n, int y2, int m2, int d2);

void main (void)
{
   int yr;
   double jd;  
   struct DATE_INFO date1;
   
   printf ("Test of date and day Coptic calendar calculation functions.\n");
   printf ("1. Test of date today.\n");

   date1 = coptic_date_today ();
   printf ("Year : %d   Month : %02d   Day : %02d\n",
           date1.year, date1.month, date1.day);
           
   printf ("\n2. Test of days between dates.\n");
   print_util_1 ();
   
   print_util_2 (3, 1, 1, 2, 13,  5);  /* +1 day, 2 = leap */
   print_util_2 (3, 1, 1, 3,  1,  1);  /*  0 day */
   print_util_2 (3, 1, 1, 3,  1,  2);  /* -1 day */
   
   print_util_2 (4, 1, 1, 3, 13,  6);  /* +1 day, 3 = leap */
   print_util_2 (4, 1, 1, 4,  1,  1);  /*  0 day */
   print_util_2 (4, 1, 1, 4,  1,  2);  /* -1 day */
   
   printf ("\n");
   print_util_2 (0, 1, 1, 1, 1, 1);  /* 1 year = 365 days */
   print_util_2 (1, 1, 1, 2, 1, 1);  /* 1 year = 365 days */
   print_util_2 (2, 1, 1, 3, 1, 1);  /* 1 year = 365 days */
   print_util_2 (3, 1, 1, 4, 1, 1);  /* 1 year = 366 days */ 
   print_util_2 (4, 1, 1, 5, 1, 1);  /* 1 year = 365 days */
   print_util_2 (5, 1, 1, 6, 1, 1);  /* 1 year = 365 days */
   print_util_2 (6, 1, 1, 7, 1, 1);  /* 1 year = 365 days */
   print_util_2 (7, 1, 1, 8, 1, 1);  /* 1 year = 366 days */ 
   
   printf ("\n");
      
   for (yr = 0; yr < 9; yr++)
       print_util_2 (yr, 1, 1, 8, 1, 1);  
   
   printf ("\n");
   
/* Difference = the offset of the Coptic calendar from JD# 0, = 1824664 */
   
   date1 = coptic_date_today ();
   print_util_2 (date1.year, date1.month, date1.day, 0, 1, 1);
   
   printf ("\n3. Test days since date.\n");
   print_util_1 ();

/* Difference since yesterday = +1 */

   date1 = coptic_date_today ();
   jd = coptic_date_to_JD0 (&date1);
   jd -= 1.0;
   date1 = JD0_to_coptic_date (jd);
   print_util_3 (&date1);

/* Difference since today = 0 */
   
   date1 = coptic_date_today ();
   print_util_3 (&date1);
 
/* Difference since tomorrow = -1 */
   
   date1 = coptic_date_today ();
   jd = coptic_date_to_JD0 (&date1);
   jd += 1.0;
   date1 = JD0_to_coptic_date (jd);
   print_util_3 (&date1);   
 
/* Difference = JD# of today - offset 1824664 */
 
   date1.year = 0;
   date1.month = 1;
   date1.day = 1;
   print_util_3 (&date1);
   
   printf ("\n4. Test days until date.\n");
   print_util_1 ();

/* Difference until yesterday = -1 */

   date1 = coptic_date_today ();
   jd = coptic_date_to_JD0 (&date1);
   jd -= 1.0;
   date1 = JD0_to_coptic_date (jd);
   print_util_4 (&date1);

/* Difference until today = 0 */
   
   date1 = coptic_date_today ();
   print_util_4 (&date1);
 
/* Difference until tomorrow = +1 */
   
   date1 = coptic_date_today ();
   jd = coptic_date_to_JD0 (&date1);
   jd += 1.0;
   date1 = JD0_to_coptic_date (jd);
   print_util_4 (&date1);   
 
/* Difference = -(JD# of today - offset 1824664 )*/
 
   date1.year = 0;
   date1.month = 1;
   date1.day = 1;
   print_util_4 (&date1);   

   printf ("\n5. Test of date N days after date.\n");
   print_util_1 ();

   print_util_5 (-1.0, 1698, 1, 1);  /* 1697 13 5, 1697 is common */
   print_util_5 ( 0.0, 1698, 1, 1);  /* 1698 01 01 */
   print_util_5 ( 1.0, 1698, 1, 1);  /* 1698 01 02 */
   print_util_5 (-1.0, 1696, 1, 1);  /* 1695 13 6, 1695 is common */
   print_util_5 ( 0.0, 1696, 1, 1);  /* 1696 01 01 */
   print_util_5 ( 1.0, 1696, 1, 1);  /* 1696 01 02 */
 
   print_util_5 (366.0, 1695, 1, 1);  /* 1696 01 01, 1695 is leap */
   print_util_5 (365.0, 1696, 1, 1);  /* 1697 01 01, 1696 is common   */
   print_util_5 (1461.0, 0, 1, 1);    /*    4 01 01, 0 is 1st yr of cycle */

/* 
   Date = today when N = JD# of today less offset of Coptic calendar
   to year 0 month 1 day 1.
*/

   date1 = coptic_date_today ();
   jd = coptic_date_to_JD0 (&date1);
   jd -= (double) (COPTIC_OFFSET + 1L);
   print_util_5 (jd, 0, 1, 1);
   
   printf ("\n6. Test of date N days before date.\n");
   print_util_1 ();

   print_util_6 (-1.0, 1696, 1, 1);  /* 1696 01 02 */
   print_util_6 ( 0.0, 1696, 1, 1);  /* 1696 01 01 */
   print_util_6 ( 1.0, 1696, 1, 1);  /* 1695 13 06, 1695 is leap */
   print_util_6 (-1.0, 1697, 1, 1);  /* 1697 01 02 */
   print_util_6 ( 0.0, 1697, 1, 1);  /* 1697 01 01 */
   print_util_6 ( 1.0, 1697, 1, 1);  /* 1696 13 05, 1696 is common */
 
   print_util_6 (365.0, 1695, 1, 1);  /* 1694 01 01, 1694 is common */
   print_util_6 (366.0, 1696, 1, 1);  /* 1695 01 01, 1695 is leap */
   print_util_6 (1461.0,   4, 1, 1);  /* 0 01 01, 0 is 1st yr of cycle */

/* 
   Date = year 0 month 1 day 1 when N = JD# of today less offset 
   of Coptic calendar from Julian Day number 0.
*/

   date1 = coptic_date_today ();
   jd = coptic_date_to_JD0 (&date1);
   jd -= (double) (COPTIC_OFFSET + 1L);
   date1 = coptic_date_today ();
   print_util_6 (jd, date1.year, date1.month, date1.day);

   printf ("\nEnd of Coptic calendar date and day function tests.\n");
 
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

   jd1 = coptic_date_to_JD0 (&date1);
   jd2 = coptic_date_to_JD0 (&date2);   
   diff = days_between_coptic_dates (&date1, &date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

void print_util_3 (struct DATE_INFO *date2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1;
   
   date1 = coptic_date_today ();
   jd1 = coptic_date_to_JD0 (&date1);
   jd2 = coptic_date_to_JD0 (date2);   
   diff = days_since_coptic_date (date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2->year, date2->month, date2->day, jd2, diff);
           
   return;          
}

void print_util_4 (struct DATE_INFO *date2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1;
   
   date1 = coptic_date_today ();
   jd1 = coptic_date_to_JD0 (&date1);
   jd2 = coptic_date_to_JD0 (date2);   
   diff = days_until_coptic_date (date2);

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
   
   date2 = coptic_date_N_days_after_date (n, &date1);
   jd1 = coptic_date_to_JD0 (&date1);
   jd2 = coptic_date_to_JD0 (&date2);   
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
   
   date1 = coptic_date_N_days_before_date (n, &date2);
   jd1 = coptic_date_to_JD0 (&date1);
   jd2 = coptic_date_to_JD0 (&date2);   
   diff = jd1 - jd2;

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

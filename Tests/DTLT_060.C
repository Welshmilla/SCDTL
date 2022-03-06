/* dtlt_060.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the date and day calculation functions for the Islamic 
   calendar system.
   
*/

#include <stdio.h>
#include "islam_2.h"

void print_util_1 (void);
void print_util_2 (int y1, int m1, int d1, int y2, int m2, int d2);
void print_util_3 (struct DATE_INFO *date2);
void print_util_4 (struct DATE_INFO *date2);
void print_util_5 (double n, int y2, int m2, int d2);
void print_util_6 (double n, int y2, int m2, int d2);

void main (void)
{
   int ah;
   double jd;  
   struct DATE_INFO date1;
   
   printf ("Test of date and day Islamic calendar calculation functions.\n");
   printf ("1. Test of date today.\n");

   date1 = islamic_date_today ();
   printf ("Year : %d   Month : %02d   Day : %02d\n",
           date1.year, date1.month, date1.day);
           
   printf ("\n2. Test of days between dates.\n");
   print_util_1 ();
   
   print_util_2 (1412, 1, 1, 1411, 12, 29);  /* +1 day, 1411 = common */
   print_util_2 (1412, 1, 1, 1412,  1,  1);  /*  0 day */
   print_util_2 (1412, 1, 1, 1412,  1,  2);  /* -1 day */
   
   print_util_2 (1413, 1, 1, 1412, 12, 30);  /* +1 day, 1412 = leap */
   print_util_2 (1413, 1, 1, 1413,  1,  1);  /*  0 day */
   print_util_2 (1413, 1, 1, 1413,  1,  2);  /* -1 day */
   
   printf ("\n");
   print_util_2 (1412, 1, 1, 1411, 1, 1);  /* 1 year = 354 days */
   print_util_2 (1413, 1, 1, 1412, 1, 1);  /* 1 year = 355 days */
   print_util_2 (2026, 1, 1, 2025, 1, 1);  /* 1 year = 354 days */
   print_util_2 (2027, 1, 1, 2026, 1, 1);  /* 1 year = 355 days */ 
   
   printf ("\n");

/* Sequence of elapsed days in the 30-year cycle is:

    Year    Elapsed    Year    Elapsed    Year    Elapsed
    ----    -------    ----    -------    ----    -------
                                                         
     1      354         11     3898        21 *   7442   
     2 *    709         12     4252        22     7796   
     3      1063        13 *   4607        23     8150   
     4      1417        14     4961        24 *   8505   
     5 *    1772        15     5315        25     8859   
     6      2126        16 *   5670        26 *   9214   
     7 *    2481        17     6024        27     9568   
     8      2835        18 *   6379        28     9922   
     9      3189        19     6733        29 *  10277   
    10 *    3544        20     7087        30    10631   
    
    The asterisk (*) denotes leap years. Source is Table IV, page 480,
    in "Elements of the Jewish and Muhammadan Calendars", Burnaby, London,
    George Bell & Sons, 1901.
*/
      
   for (ah = 32; ah < 62; ah++)
       print_util_2 (ah, 1, 1, 31, 1, 1);  
   
   printf ("\n");
   
/* Difference = the offset of the Islamic calendar from JD# 0, = 1948440 */
   
   date1 = islamic_date_today ();
   print_util_2 (date1.year, date1.month, date1.day, 1, 1, 1);
   
   printf ("\n3. Test days since date.\n");
   print_util_1 ();

/* Difference since yesterday = +1 */

   date1 = islamic_date_today ();
   jd = islamic_date_to_JD0 (&date1);
   jd -= 1.0;
   date1 = JD0_to_islamic_date (jd);
   print_util_3 (&date1);

/* Difference since today = 0 */
   
   date1 = islamic_date_today ();
   print_util_3 (&date1);
 
/* Difference since tomorrow = -1 */
   
   date1 = islamic_date_today ();
   jd = islamic_date_to_JD0 (&date1);
   jd += 1.0;
   date1 = JD0_to_islamic_date (jd);
   print_util_3 (&date1);   
 
/* Difference = JD# of today - offset 1948440 */
 
   date1.year = 1;
   date1.month = 1;
   date1.day = 1;
   print_util_3 (&date1);
   
   printf ("\n4. Test days until date.\n");
   print_util_1 ();

/* Difference until yesterday = -1 */

   date1 = islamic_date_today ();
   jd = islamic_date_to_JD0 (&date1);
   jd -= 1.0;
   date1 = JD0_to_islamic_date (jd);
   print_util_4 (&date1);

/* Difference until today = 0 */
   
   date1 = islamic_date_today ();
   print_util_4 (&date1);
 
/* Difference until tomorrow = +1 */
   
   date1 = islamic_date_today ();
   jd = islamic_date_to_JD0 (&date1);
   jd += 1.0;
   date1 = JD0_to_islamic_date (jd);
   print_util_4 (&date1);   
 
/* Difference = -(JD# of today - offset 1948440 )*/
 
   date1.year = 1;
   date1.month = 1;
   date1.day = 1;
   print_util_4 (&date1);   

   printf ("\n5. Test of date N days after date.\n");
   print_util_1 ();

   print_util_5 (-1.0, 1412, 1, 1);  /* 1411 12 29, 1411 is common */
   print_util_5 ( 0.0, 1412, 1, 1);  /* 1412 01 01 */
   print_util_5 ( 1.0, 1412, 1, 1);  /* 1412 01 02 */
 
   print_util_5 (354.0, 1411, 1, 1);  /* 1412 01 01, 1411 is common */
   print_util_5 (355.0, 1412, 1, 1);  /* 1413 01 01, 1412 is leap   */
   print_util_5 (10631.0, 31, 1, 1);  /* 61 01 01, 31 is 1st yr of cycle */

/* Date = today when N = JD# of today less offset of Islamic calendar */

   date1 = islamic_date_today ();
   jd = islamic_date_to_JD0 (&date1);
   jd -= 1948440.0;  
   print_util_5 (jd, 1, 1, 1);
   
   printf ("\n6. Test of date N days before date.\n");
   print_util_1 ();

   print_util_6 (-1.0, 1412, 1, 1);  /* 1412 01 02 */
   print_util_6 ( 0.0, 1412, 1, 1);  /* 1412 01 01 */
   print_util_6 ( 1.0, 1412, 1, 1);  /* 1411 12 29, 1411 is common */
 
   print_util_6 (354.0, 1412, 1, 1);  /* 1411 01 01, 1411 is common */
   print_util_6 (355.0, 1413, 1, 1);  /* 1412 01 01, 1412 is leap */
   print_util_6 (10631.0, 61, 1, 1);  /* 31 01 01, 31 is 1st yr of cycle */

/* 
   Date = A. H. 1 Muharram 1 when N = JD# of today less offset 
   of Islamic calendar from Julian Day number 0.
*/

   date1 = islamic_date_today ();
   jd = islamic_date_to_JD0 (&date1);
   jd -= 1948440.0;
   date1 = islamic_date_today ();
   print_util_6 (jd, date1.year, date1.month, date1.day);

   printf ("\nEnd of Islamic calendar date and day function tests.\n");
 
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

   jd1 = islamic_date_to_JD0 (&date1);
   jd2 = islamic_date_to_JD0 (&date2);   
   diff = days_between_islamic_dates (&date1, &date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

void print_util_3 (struct DATE_INFO *date2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1;
   
   date1 = islamic_date_today ();
   jd1 = islamic_date_to_JD0 (&date1);
   jd2 = islamic_date_to_JD0 (date2);   
   diff = days_since_islamic_date (date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2->year, date2->month, date2->day, jd2, diff);
           
   return;          
}

void print_util_4 (struct DATE_INFO *date2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1;
   
   date1 = islamic_date_today ();
   jd1 = islamic_date_to_JD0 (&date1);
   jd2 = islamic_date_to_JD0 (date2);   
   diff = days_until_islamic_date (date2);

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
   
   date2 = islamic_date_N_days_after_date (n, &date1);
   jd1 = islamic_date_to_JD0 (&date1);
   jd2 = islamic_date_to_JD0 (&date2);   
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
   
   date1 = islamic_date_N_days_before_date (n, &date2);
   jd1 = islamic_date_to_JD0 (&date1);
   jd2 = islamic_date_to_JD0 (&date2);   
   diff = jd1 - jd2;

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

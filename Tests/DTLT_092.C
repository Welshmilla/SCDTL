/* dtlt_092.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests the date and day calculation functions for the French 
   Revolutionary, or Republican, calendar (FRC) system.
   
*/

#include <stdio.h>
#include "frc_2.h" 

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
   
   printf ("Test of date and day FRC calendar calculation functions.\n");
   printf ("1. Test of date today.\n\n");

   date1 = frc_date_today ();
   printf ("Year : %d   Month : %02d   Day : %02d\n",
           date1.year, date1.month, date1.day);
           
   printf ("\n2. Test of days between dates.\n");
   print_util_1 ();
   
   print_util_2 (1, 1, 1, 1, 1, 1);    /*     0 days */
   print_util_2 (2, 1, 1, 1, 1, 1);    /*   365 days */
   print_util_2 (3, 1, 1, 1, 1, 1);    /*   730 days */
   print_util_2 (4, 1, 1, 1, 1, 1);    /*  1096 days, An 3 is a LY */
   print_util_2 (5, 1, 1, 1, 1, 1);    /*  1461 days, 1 Franciade */
   print_util_2 (9, 1, 1, 1, 1, 1);    /*  2922 days, 2 Franciades */
   print_util_2 (13, 1, 1, 1, 1, 1);   /*  4383 days, 3 Franciades */
   
   print_util_2 (1, 1, 1, 1,  1,  2);  /*    -1 days */
   
   print_util_2 (2, 1, 1, 1, 13, 5);  /* +1 day, An 1 is common */
   print_util_2 (2, 1, 1, 2,  1, 1);  /*  0 day */
   print_util_2 (2, 1, 1, 2,  1, 2);  /* -1 day */
   
   print_util_2 (14, 4, 11, 1, 1, 1);  /* duration of FRC in days */
   
   date1 = frc_date_today ();
   print_util_2 (date1.year, date1.month, date1.day, 1, 1, 1);
   
   printf ("\n3. Test days since date.\n");
   print_util_1 ();

/* Difference since yesterday = +1 */

   date1 = frc_date_today ();
   jd = frc_date_to_JD0 (&date1);
   jd -= 1.0;
   date1 = JD0_to_frc_date (jd);
   print_util_3 (&date1);

/* Difference since today = 0 */
   
   date1 = frc_date_today ();
   print_util_3 (&date1);
 
/* Difference since tomorrow = -1 */
   
   date1 = frc_date_today ();
   jd = frc_date_to_JD0 (&date1);
   jd += 1.0;
   date1 = JD0_to_frc_date (jd);
   print_util_3 (&date1);   
 
/* Difference = JD# of today - offset 2375840 */
 
   date1.year = 1;
   date1.month = 1;
   date1.day = 1;
   print_util_3 (&date1);
   
   printf ("\n4. Test days until date.\n");
   print_util_1 ();

/* Difference until yesterday = -1 */

   date1 = frc_date_today ();
   jd = frc_date_to_JD0 (&date1);
   jd -= 1.0;
   date1 = JD0_to_frc_date (jd);
   print_util_4 (&date1);

/* Difference until today = 0 */
   
   date1 = frc_date_today ();
   print_util_4 (&date1);
 
/* Difference until tomorrow = +1 */
   
   date1 = frc_date_today ();
   jd = frc_date_to_JD0 (&date1);
   jd += 1.0;
   date1 = JD0_to_frc_date (jd);
   print_util_4 (&date1);   
 
/* Difference = -(JD# of today - offset 2375840 )*/
 
   date1.year = 1;
   date1.month = 1;
   date1.day = 1;
   print_util_4 (&date1);   

   printf ("\n5. Test of date N days after date.\n");
   print_util_1 ();

   print_util_5 (-1.0, 3, 1, 1);  /* 2 13 05, An 2 is common */
   print_util_5 ( 0.0, 3, 1, 1);  /* 3 01 01 */
   print_util_5 ( 1.0, 3, 1, 1);  /* 3 01 02 */
   
   print_util_5 (-1.0, 4, 1, 1);  /* 3 13 06, An 3 is leap */
   print_util_5 ( 0.0, 4, 1, 1);  /* 4 01 01 */
   print_util_5 ( 1.0, 4, 1, 1);  /* 4 01 02 */
 
   print_util_5 (0.0, 1, 1, 1);     /* 1 01 01, no difference */
   print_util_5 (365.0, 1, 1, 1);   /* 2 01 01, 1 common year */
   print_util_5 (730.0, 1, 1, 1);   /* 3 01 01, 2 common years */
   print_util_5 (1096.0, 1, 1, 1);  /* 4 01 01, An 3 is a LY */
   print_util_5 (1461.0, 1, 1, 1);  /* 5 01 01, 1 Franciade */
   print_util_5 (2922.0, 1, 1, 1);  /* 9 01 01, 2 Franciades */
   print_util_5 (4383.0, 1, 1, 1);  /* 13 01 01, 3 Franciades */

/* Date = today when N = JD# of today less offset of FRC */

   date1 = frc_date_today ();
   jd = frc_date_to_JD0 (&date1);
   jd -= 2375840.0;  
   print_util_5 (jd, 1, 1, 1);
   
   printf ("\n6. Test of date N days before date.\n");
   print_util_1 ();

   print_util_6 (-1.0, 2, 1, 1);  /* 2 01 02 */
   print_util_6 ( 0.0, 2, 1, 1);  /* 2 01 01 */
   print_util_6 ( 1.0, 2, 1, 1);  /* 1 13 05, An 1 is common */
   
   print_util_6 (-1.0, 4, 1, 1);  /* 4 01 02 */
   print_util_6 ( 0.0, 4, 1, 1);  /* 4 01 01 */
   print_util_6 ( 1.0, 4, 1, 1);  /* 3 13 06, An 3 is leap */
 
   print_util_6 (0.0, 5, 1, 1);      /* 5 01 01, no difference */
   print_util_6 (365.0, 5, 1, 1);    /* 4 01 01, An 4 is common */
   print_util_6 (731.0, 5, 1, 1);    /* 3 01 01, An 3 is leap */
   print_util_6 (1096.0, 5, 1, 1);   /* 2 01 01, An 2 is common */
   print_util_6 (1461.0, 5, 1, 1);   /* 1 01 01, An 1 is common */
   print_util_6 (2922.0, 9, 1, 1);   /* 1 01 01, 2 Franciades */
   print_util_6 (4383.0, 13, 1, 1);  /* 1 01 01, 3 Franciades */

/* 
   Date = Day 1 Month 1 Year 1 when N = JD# of today less offset 
   of FRC from Julian Day number 0.
*/

   date1 = frc_date_today ();
   jd = frc_date_to_JD0 (&date1);
   jd -= 2375840.0;
   date1 = frc_date_today ();
   print_util_6 (jd, date1.year, date1.month, date1.day);

   printf ("\nEnd of FRC calendar date and day function tests.\n");
 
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

   jd1 = frc_date_to_JD0 (&date1);
   jd2 = frc_date_to_JD0 (&date2);   
   diff = days_between_frc_dates (&date1, &date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

void print_util_3 (struct DATE_INFO *date2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1;
   
   date1 = frc_date_today ();
   jd1 = frc_date_to_JD0 (&date1);
   jd2 = frc_date_to_JD0 (date2);   
   diff = days_since_frc_date (date2);

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2->year, date2->month, date2->day, jd2, diff);
           
   return;          
}

void print_util_4 (struct DATE_INFO *date2)
{
   double jd1, jd2, diff;
   struct DATE_INFO date1;
   
   date1 = frc_date_today ();
   jd1 = frc_date_to_JD0 (&date1);
   jd2 = frc_date_to_JD0 (date2);   
   diff = days_until_frc_date (date2);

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
   
   date2 = frc_date_N_days_after_date (n, &date1);
   jd1 = frc_date_to_JD0 (&date1);
   jd2 = frc_date_to_JD0 (&date2);   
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
   
   date1 = frc_date_N_days_before_date (n, &date2);
   jd1 = frc_date_to_JD0 (&date1);
   jd2 = frc_date_to_JD0 (&date2);   
   diff = jd1 - jd2;

   printf ("%5d %2d %2d   %10.1lf   %5d %2d %2d   %10.1lf   %10.1lf\n",
           date1.year, date1.month, date1.day, jd1, 
           date2.year, date2.month, date2.day, jd2, diff);
           
   return;          
}

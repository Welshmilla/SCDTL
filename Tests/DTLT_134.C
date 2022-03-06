/* dtlt_134.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of the date and day calculation functions for the Persian Solar 
   calendar.

   The original code for the Persian Solar calendar was supplied by Mr.
   Hamed Eshraghian. It has been modified for consistency with the 
   general SCDTL system. 

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "persis_2.h" 

void print_util_3 (void);
void print_util_4 (struct DATE_INFO *date);
void print_util_5 (struct DATE_INFO *date);
void print_util_6 (void);
void print_util_7 (struct DATE_INFO *date, double n);
void print_util_8 (struct DATE_INFO *date, double n);

void main (void)
{
   int i;
   double jd, n;
   struct DATE_INFO date;   
      
   printf ("Tests of Persian Solar calendar date and day routines.\n");

   printf ("\n1. Test of Persian Solar date today routine.\n");
   date = persis_date_today ();
   jd = persis_date_to_JD0 (&date);
   printf ("Year : %d  Month : %d  Day : %d   Julian Day : %10.1lf\n", 
           date.year, date.month, date.day, jd);
           
   printf ("\n2. Test of days-until routine.\n");
   print_util_3 ();
   
   date = persis_date_today ();        /* until tomorrow = +1.0 days */ 
   jd = persis_date_to_JD0 (&date);
   jd += 1.0;
   date = JD0_to_persis_date (jd);
   print_util_4 (&date);
   
   date = persis_date_today ();        /* until today = 0.0 days */
   print_util_4 (&date);
   
   date = persis_date_today ();        /* until yesterday = -1.0 days */
   jd = persis_date_to_JD0 (&date);
   jd -= 1.0;
   date = JD0_to_persis_date (jd);
   print_util_4 (&date);

   date = make_date (1, 1, 1);
   print_util_4 (&date);               /* until epoch */
   
   date = make_date (32767, 12, 29);
   print_util_4 (&date);               /* last representable date */
   
   printf ("\n3. Test of days-since routine.\n");
   print_util_3 ();
   
   date = persis_date_today ();        /* since tomorrow = -1.0 days */
   jd = persis_date_to_JD0 (&date);
   jd += 1.0;
   date = JD0_to_persis_date (jd);
   print_util_5 (&date);
   
   date = persis_date_today ();        /* since today = 0.0 days */
   print_util_5 (&date);
   
   date = persis_date_today ();        /* since yesterday = 1.0 days */
   jd = persis_date_to_JD0 (&date);
   jd -= 1.0;
   date = JD0_to_persis_date (jd);
   print_util_5 (&date);
   
   date = make_date (1, 1, 1);
   print_util_5 (&date);               /* until epoch */
   
   date = make_date (32767, 12, 29);
   print_util_5 (&date);               /* last representable date */
   
   printf ("\n4. Test of date-N-days-after routine.\n");
   print_util_6 ();
   date = persis_date_today ();
   print_util_7 (&date, 1.0);          /* +1.0 after today = tomorrow */
   print_util_7 (&date, 0.0);          /*  0.0 after today = today */
   print_util_7 (&date, -1.0);         /* -1.0 after today = yesterday */
   
   date = make_date (32767, 12, 29);
   print_util_7 (&date, -1.0);         /* -1.0 after last = last - 1 */
   print_util_7 (&date,  0.0);         /*  0.0 after last = last */
   print_util_7 (&date,  1.0);         /*  1.0 after last checks max */
   
   date = make_date (1, 1, 1);
   print_util_7 (&date, -1.0);         /* -1.0 after first checks min */
   print_util_7 (&date,  0.0);         /*  0.0 after first = first */
   print_util_7 (&date,  1.0);         /*  1.0 after first = first + 1 */
   
   printf ("\n5. Test of date-N-days-before routine.\n");
   print_util_6 ();
   date = persis_date_today ();
   print_util_8 (&date, 1.0);          /* +1.0 before today = yesterday */
   print_util_8 (&date, 0.0);          /*  0.0 before today = today */
   print_util_8 (&date, -1.0);         /* -1.0 before today = tomorrow */
   
   date = make_date (32767, 12, 29);
   print_util_8 (&date, 1.0);          /* +1.0 before last = last - 1 */
   print_util_8 (&date, 0.0);          /*  0.0 before last = last */
   print_util_8 (&date, -1.0);         /* -1.0 before last checks max */
   
   date = make_date (1, 1, 1);
   print_util_8 (&date, 1.0);          /* +1.0 before checks min */
   print_util_8 (&date, 0.0);          /*  0.0 before first = first */
   print_util_8 (&date, -1.0);         /* -1.0 before first = first + 1 */

/* Check -1.0 through +1.0 days after today, by 0.1 day increments */

   printf ("\n6. Test of effect of fractional days with N days after.\n");
   print_util_6 ();
   date = persis_date_today ();   
   
   for (i = -10; i < 11; i++) 
       {
       n = ((double) i) / 10.0;
       print_util_7 (&date, n);
       }
       
   printf ("\nEnd of Persian Solar calendar date and day routine tests.\n");
          
   return;
}

void print_util_3 (void)
{
   printf ("- Source Date -   - Target Date -\n");
   printf ("Year  Month Day   Year  Month Day   -- Days --\n");
   printf ("----- ----- ---   ----- ----- ---   ----------\n\n");
   
   return;
}

void print_util_4 (struct DATE_INFO *date)
{
   double n;
   struct DATE_INFO date2;
   
   date2 = persis_date_today ();   
   n = days_until_persis_date (date);
   printf ("%5d %5d %3d   %5d %5d %3d   %10.1lf\n",
           date2.year, date2.month, date2.day,
           date->year, date->month, date->day, n); 
   
   return;
}

void print_util_5 (struct DATE_INFO *date)
{
   double n;
   struct DATE_INFO date2;
   
   date2 = persis_date_today ();   
   n = days_since_persis_date (date);
   printf ("%5d %5d %3d   %5d %5d %3d   %10.1lf\n",
           date2.year, date2.month, date2.day,
           date->year, date->month, date->day, n); 
   
   return;
}

void print_util_6 (void)
{
   printf ("- Source Date -                - Target Date -\n");
   printf ("Year  Month Day   -- Days --   Year  Month Day\n");
   printf ("----- ----- ---   ----------   ----- ----- ---\n\n");
   
   return;
}

void print_util_7 (struct DATE_INFO *date, double n)
{
   struct DATE_INFO date2;
   
   date2 = date_N_days_after_persis_date (n, date);   
   printf ("%5d %5d %3d   %10.1lf   %5d %5d %3d\n",
           date->year, date->month, date->day, n, 
           date2.year, date2.month, date2.day); 
   
   return;
}

void print_util_8 (struct DATE_INFO *date, double n)
{
   struct DATE_INFO date2;
   
   date2 = date_N_days_before_persis_date (n, date);   
   printf ("%5d %5d %3d   %10.1lf   %5d %5d %3d\n",
           date->year, date->month, date->day, n, 
           date2.year, date2.month, date2.day); 
   
   return;
}

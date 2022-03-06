/* dtlt_137.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of the date and day calculation functions for the Baha'i 
   calendar.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "bahai_2.h" 

void print_util_3 (void);
void print_util_4 (struct DATE_INFO *date);
void print_util_5 (struct DATE_INFO *date);
void print_util_6 (void);
void print_util_7 (struct DATE_INFO *date, double n);
void print_util_8 (struct DATE_INFO *date, double n);

void main (void)
{
   double jd;
   struct DATE_INFO date;   
      
   printf ("Tests of Baha'i calendar date and day routines.\n");

   printf ("\n1. Test of Baha'i date today routine.\n");
   date = bahai_date_today ();
   jd = bahai_date_to_JD0 (&date);
   printf ("Year : %d  Month : %d  Day : %d   Julian Day : %10.1lf\n", 
           date.year, date.month, date.day, jd);
           
   printf ("\n2. Test of days-until routine.\n");
   print_util_3 ();
   
   date = bahai_date_today ();        /* until tomorrow = +1.0 days */ 
   jd = bahai_date_to_JD0 (&date);
   jd += 1.0;
   date = JD0_to_bahai_date (jd);
   print_util_4 (&date);
   
   date = bahai_date_today ();        /* until today = 0.0 days */
   print_util_4 (&date);
   
   date = bahai_date_today ();        /* until yesterday = -1.0 days */
   jd = bahai_date_to_JD0 (&date);
   jd -= 1.0;
   date = JD0_to_bahai_date (jd);
   print_util_4 (&date);
   
   printf ("\n3. Test of days-since routine.\n");
   print_util_3 ();
   
   date = bahai_date_today ();        /* since tomorrow = -1.0 days */
   jd = bahai_date_to_JD0 (&date);
   jd += 1.0;
   date = JD0_to_bahai_date (jd);
   print_util_5 (&date);
   
   date = bahai_date_today ();        /* since today = 0.0 days */
   print_util_5 (&date);
   
   date = bahai_date_today ();        /* since yesterday = 1.0 days */
   jd = bahai_date_to_JD0 (&date);
   jd -= 1.0;
   date = JD0_to_bahai_date (jd);
   print_util_5 (&date);
   
   printf ("\n4. Test of date-N-days-after routine.\n");
   print_util_6 ();
   date = bahai_date_today ();
   print_util_7 (&date, 1.0);          /* +1.0 after today = tomorrow */
   print_util_7 (&date, 0.0);          /*  0.0 after today = today */
   print_util_7 (&date, -1.0);         /* -1.0 after today = yesterday */
   
   printf ("\n5. Test of date-N-days-before routine.\n");
   print_util_6 ();
   date = bahai_date_today ();
   print_util_8 (&date, 1.0);          /* +1.0 before today = yesterday */
   print_util_8 (&date, 0.0);          /*  0.0 before today = today */
   print_util_8 (&date, -1.0);         /* -1.0 before today = tomorrow */

   printf ("\nEnd of Baha'i calendar date and day routine tests.\n");
          
   return;
}

void print_util_3 (void)
{
   printf ("- Date Today --   - Target Date -\n");
   printf ("Year  Month Day   Year  Month Day   -- Days --\n");
   printf ("----- ----- ---   ----- ----- ---   ----------\n\n");
   
   return;
}

void print_util_4 (struct DATE_INFO *date)
{
   double n;
   struct DATE_INFO date2;
   
   date2 = bahai_date_today ();   
   n = days_until_bahai_date (date);
   printf ("%5d %5d %3d   %5d %5d %3d   %10.1lf\n",
           date2.year, date2.month, date2.day,
           date->year, date->month, date->day, n); 
   
   return;
}

void print_util_5 (struct DATE_INFO *date)
{
   double n;
   struct DATE_INFO date2;
   
   date2 = bahai_date_today ();   
   n = days_since_bahai_date (date);
   printf ("%5d %5d %3d   %5d %5d %3d   %10.1lf\n",
           date2.year, date2.month, date2.day,
           date->year, date->month, date->day, n); 
   
   return;
}

void print_util_6 (void)
{
   printf ("- Date Today --                - Target Date -\n");
   printf ("Year  Month Day   -- Days --   Year  Month Day\n");
   printf ("----- ----- ---   ----------   ----- ----- ---\n\n");
   
   return;
}

void print_util_7 (struct DATE_INFO *date, double n)
{
   struct DATE_INFO date2;
   
   date2 = bahai_date_N_days_after_date (n, date);   
   printf ("%5d %5d %3d   %10.1lf   %5d %5d %3d\n",
           date->year, date->month, date->day, n, 
           date2.year, date2.month, date2.day); 
   
   return;
}

void print_util_8 (struct DATE_INFO *date, double n)
{
   struct DATE_INFO date2;
   
   date2 = bahai_date_N_days_before_date (n, date);   
   printf ("%5d %5d %3d   %10.1lf   %5d %5d %3d\n",
           date->year, date->month, date->day, n, 
           date2.year, date2.month, date2.day); 
   
   return;
}

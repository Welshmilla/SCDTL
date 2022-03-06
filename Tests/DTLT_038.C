/* dtlt_038.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of Julian Day to Jewish date conversion routine.

   References are to 'The Comprehensive Hebrew Calendar', Arthur Spier,
   Behrman House, Inc., New York, 1952, ISBN 0-87441-050-9.

   This test 'round trips' the dates for the selected 14 sample
   Kebioth years, checking for closure.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "jewish_2.h"

void print_util_2 (int am);
void print_util (struct DATE_INFO *date_in);

/* Code starts */

void main (void)
{
   printf ("Test of Julian Day to Jewish date conversion routine.\n");
   printf ("The 14 Kebioth sample years, round trip, check discrepancy.\n\n");

   print_util_2 (5726);
   print_util_2 (5737);
   print_util_2 (5735);
   print_util_2 (5728);
   print_util_2 (5729);
   print_util_2 (5734);
   print_util_2 (5723);
   print_util_2 (5722);
   print_util_2 (5714);
   print_util_2 (5730);
   print_util_2 (5738);
   print_util_2 (5725);
   print_util_2 (5727);
   print_util_2 (5736);
   
   printf ("\nEnd of JD# to Jewish date conversion tests.\n");
   
   return;
}

void print_util_2 (int am)
{
   int end_month, end_day;
   struct DATE_INFO date;

   printf ("Year : %d\n", am);

   date.year = am;
   
   if (jewish_leap_year (date.year))
      end_month = 14;
   else
      end_month = 13;    
   
   for (date.month = 1; date.month < end_month; date.month++)
       {
       end_day = jewish_days_in_month (date.year, date.month) + 1;
       
       for (date.day = 1; date.day < end_day; date.day++)
           print_util (&date);
       }

   printf ("\n");
   
   return;
}

void print_util (struct DATE_INFO *date_in)
{
   double jd;
   struct DATE_INFO date_out;
   
   jd = jewish_date_to_JD0 (date_in);
   date_out = JD0_to_jewish_date (jd);

   if ( (date_in->year != date_out.year) || 
        (date_in->month != date_out.month) ||
        (date_in->day != date_out.day) )
      {   
      printf ("\nDiscrepancy found.\n");
      printf ("Date in  : Year : %4d   Month : %2d   Day : %2d\n",
               date_in->year, date_in->month, date_in->day);
      printf ("Date out : Year : %4d   Month : %2d   Day : %2d\n",
               date_out.year, date_out.month, date_out.day);
      }
        
   return;  
}

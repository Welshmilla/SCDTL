/* dtlt_037.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test of Julian Day to Jewish date conversion routine.

   References are to 'The Comprehensive Hebrew Calendar', Arthur Spier,
   Behrman House, Inc., New York, 1952, ISBN 0-87441-050-9.

   This test 'round trips' the dates in the year A.M. 5700. It duplicates
   the date values on the two pages (unnumbered) in Spier for the year
   A.M. 5700, and checks for discrepancy between the date generated and
   the date returned by the 'JD0_to_jewish_date ()' routine. Spier does
   not include Julian Day numbers in his work.

*/

#include <stdio.h>
#include "scdtl_2.h"
#include "jewish_2.h"

void print_util (struct DATE_INFO *date_in);

/* Code starts */

void main (void)
{
   int end_month, end_day;
   struct DATE_INFO date;

   printf ("Test of Julian Day to Jewish date conversion routine.\n");
   printf ("  Date In                  Date Out \n");
   printf ("Year Mo Da   Julian Day   Year Mo Da\n");
   printf ("---- -- --   ----------   ---- -- --\n\n");
   
   date.year = 5700;
   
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
       
   printf ("\nEnd of JD# to Jewish date conversion tests.\n");
   
   return;
}

void print_util (struct DATE_INFO *date_in)
{
   double jd;
   struct DATE_INFO date_out;
   
   jd = jewish_date_to_JD0 (date_in);
   date_out = JD0_to_jewish_date (jd);
   printf ("%4d %2d %2d   %10.1lf   %4d %2d %2d\n",
           date_in->year, date_in->month, date_in->day, jd,
           date_out.year, date_out.month, date_out.day);
        
   return;  
}

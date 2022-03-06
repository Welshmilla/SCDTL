/* dtlt_047.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test program for determining the date limits for the accuracy
   of the type double, when used as a complete Julian Day number,
   containing both date and time information.
*/

#include <stdio.h>
#include "scdtl_2.h"

void main (void)
{
   long jdl;
   double jd, jd0, frac;
   struct DATE_INFO date_in, date_out;
   struct TIME_INFO time_in, time_out;

   printf ("Test of accuracy limit of type double for JD#\n\n");
   printf ("------ Input ---------   ------ Output --------\n");
   printf ("-- Date ---   - Time -   -- Date ---   - Time -\n");
   printf ("Year  Mo Da   Hr Mn Se   Year  Mo Da   Hr Mn Se\n");
   printf ("----- -- --   -- -- --   ----- -- --   -- -- --\n\n");
   
   time_in = make_time (12, 34, 56);

/* Sample 3 million days every 100,000 days. */
   
   for (jdl = 0L; jdl < 3000001L; jdl += 100000L)
       {
       jd = (double) jdl;
       date_in = JD0_to_date (jd);
       jd = date_and_time_to_JD (&date_in, &time_in);
       jd0 = JD_date_part (jd);
       frac = JD_time_part (jd);
       date_out = JD0_to_date (jd0);
       time_out = fraction_to_time (frac);
       printf ("%5d %02d %02d   %02d %02d %02d   ",
               date_in.year, date_in.month, date_in.day,
               time_in.hours, time_in.minutes, time_in.seconds);
       printf ("%5d %02d %02d   %02d %02d %02d\n",
               date_out.year, date_out.month, date_out.day,
               time_out.hours, time_out.minutes, time_out.seconds);
       }
       
   printf ("\nEnd of test of accuracy limit of type double as JD#.\n");
   
   return;
}

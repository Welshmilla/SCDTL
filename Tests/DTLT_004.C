/* dtlt_004.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Test bed for the 'days_since_date' function.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "scdtl_3.h"

void main (void)
{
   int d;
   double jd, jd_count, difference;
   long jdl, jd_beg, jd_end;
   struct DATE_INFO d1;
   struct DATE_INFO d2;
   
   printf ("\nTest of days_since_date function.\n\n");
   printf ("1. Test of Gregorian-Julian calendar interface.\n\n");
   printf ("------ Date ------    ----- Today -----   Days since\n");
   printf ("Year   Month   Day    Year   Month  Day      date   \n");
   printf ("----   -----   ---    ----   -----  ---   ----------\n\n");

   d2 = get_system_date ();
   
   d1.month = 10;
   d1.year = 1582;
   
   for (d = 1; d < 32; d++)
       {
       d1.day = d;
       difference = days_since_date (&d1);
       printf ("%4d    %2d      %2d    %4d     %2d    %2d   %10.2lf\n",
               d1.year, d1.month, d1.day, d2.year, d2.month, d2.day, 
               difference);
       }
       
   printf ("\n2. Test of crossing current date boundary.\n\n");
   printf ("------ Date ------    ----- Today -----   Days since\n");
   printf ("Year   Month   Day    Year   Month  Day      date   \n");
   printf ("----   -----   ---    ----   -----  ---   ----------\n\n");

   jd = date_to_JD0 (&d2);
   jd_beg = (long) (jd) - 10L;
   jd_end = (long) (jd) + 11L;
   
   for (jdl = jd_beg; jdl < jd_end; jdl++)
       {
       jd_count = (double) jdl;
       d1 = JD0_to_date (jd_count);
       difference = days_since_date (&d1);
       printf ("%4d    %2d      %2d    %4d     %2d    %2d   %10.2lf\n",
               d1.year, d1.month, d1.day, d2.year, d2.month, d2.day, 
               difference);
       }

   printf ("\nEnd of test of days_since_date function.\n");
       
   return;  
}

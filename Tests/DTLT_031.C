/* dtlt_031.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of conversions for dates in the Jewish calendar to and from the 
   Julian Day number.

   References are to 'Elements of the Jewish and Muhammadan Calendars',
   Sherrard Beaumont Burnaby, London, George Bell & Sons, 1901.
   
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "jewish_2.h"

/* Code starts */

void main (void)
{
   double jd;
   struct DATE_INFO t1_date, n15_date, w1_date, w15_date;

/* This test repeats the dates given in Burnaby, pages 301-364. */
   
   printf ("Test of Tishri 1 and Nisan 15 for A.M. 4371 - 6764.\n\n");
   printf ("        Tishri 1     Nisan 15 \n");
   printf ("A.M.    Western      Western  \n");
   printf ("Year   Year Mn Da   Year Mn Da\n");
   printf ("----   ---- -- --   ---- -- --\n\n");
   
   t1_date.month = 1;
   t1_date.day = 1;
   n15_date.day = 15;
   
   for (t1_date.year = 4371; t1_date.year < 6765; t1_date.year++)
       {
       jd = jewish_date_to_JD0 (&t1_date);
       w1_date = JD0_to_date (jd);
       n15_date.year = t1_date.year;
       
       if (jewish_leap_year (n15_date.year) )
          n15_date.month = 8;
       else
          n15_date.month = 7;

       jd = jewish_date_to_JD0 (&n15_date);
       w15_date = JD0_to_date (jd);
       
       printf ("%4d   %4d %2d %2d   %4d %2d %2d\n",
               t1_date.year, w1_date.year, w1_date.month, w1_date.day,
               w15_date.year, w15_date.month, w15_date.day);
       }

   printf ("\nEnd of Jewish calendar Julian Day conversion tests.\n");
   
   return;
}

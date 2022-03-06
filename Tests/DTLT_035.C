/* dtlt_035.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Tests of conversions for dates in the Islamic calendar to and from 
   the equivalent Western calendar date.

   References are to 'Elements of the Jewish and Muhammadan Calendars,
   with Rules and Tables and Explanatory Notes on the Julian and 
   Gregorian Calendars', Reverend Sherrard Beaumont Burnaby, London,
   George Bell & Sons, 1901.
*/

#include <stdio.h>
#include "scdtl_2.h"
#include "islam_2.h"

/* Code starts */

void main (void)
{
   double jd;
   struct DATE_INFO idate, wdate;

/* This test repeats the dates given in Burnaby, pages 481 - 508. */
   
   printf ("Test of Muharram 1 for A.H. 1 to 2460.\n\n");
   printf ("A.H.    Western\n");
   printf ("Year   Year Mn Da\n");
   printf ("----   ---- -- --\n\n");
   
   idate.month = 1;
   idate.day = 1;
   
   for (idate.year = 1; idate.year < 2461; idate.year++)
       {
       jd = islamic_date_to_JD0 (&idate);
       wdate = JD0_to_date (jd);
       printf ("%4d   %4d %2d %2d\n",
               idate.year, wdate.year, wdate.month, wdate.day);
       }

   printf ("\nEnd of Islamic calendar Burnaby conversion tests.\n");
   
   return;
}
